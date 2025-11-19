#include "bootloader.h"
#include "crc32.h"
#include "mqtt_client.h"
#include "firebase_fs.h"
#include "config.h"
#include <LittleFS.h>

// buffer pour construire les paquets
static uint8_t packet[100];

// helper: envoi du paquet vers le bootloader via UART (Serial2)
static void sendPacket(uint8_t len) {
  for (uint8_t i = 0; i < len; i++) {
    BOOTLOADER_UART.write(packet[i]);
    Serial.printf("%02X ", packet[i]);
  }
  Serial.println();
}

// helper: lecture de la réponse (blocking simple)
static void receiveReply(uint8_t expectedLen) {
  for (uint8_t i = 0; i < expectedLen; i++) {
    while (!BOOTLOADER_UART.available()) {
      delay(1);
    }
    packet[i] = BOOTLOADER_UART.read();
    // si NACK détecté, arrête la lecture
    if (packet[0] == NOT_ACKNOWLEDGE) break;
  }
}

/* ---- Commandes ----
   Chaque fonction construit un paquet, calcule CRC, envoie, lit réponse et publie via MQTT.
*/

void Send_CMD_Read_CID() {
  char reply[32];
  String s = "Chip ID: 0x";

  packet[0] = 5;
  packet[1] = 0x10;
  *((uint32_t*)(packet + 2)) = calculateCRC32(packet, 2);

  sendPacket(6);
  receiveReply(2);

  if (packet[0] == NOT_ACKNOWLEDGE) {
    s = "NACK";
  } else {
    s += String(packet[1], HEX);
    s += String(packet[0], HEX);
  }

  s.toCharArray(reply, sizeof(reply));
  mqttPublishReply(reply);
}

void Send_CMD_Read_Protection_Level() {
  char reply[32];
  String s = "Protection Level: ";

  packet[0] = 5;
  packet[1] = 0x11;
  *((uint32_t*)(packet + 2)) = calculateCRC32(packet, 2);

  sendPacket(6);
  receiveReply(1);

  if (packet[0] == NOT_ACKNOWLEDGE) s = "NACK";
  else s += String(packet[0], HEX);

  s.toCharArray(reply, sizeof(reply));
  mqttPublishReply(reply);
}

void Send_CMD_Jump_To_Application() {
  char reply[32];
  String s;

  packet[0] = 5;
  packet[1] = 0x12;
  *((uint32_t*)(packet + 2)) = calculateCRC32(packet, 2);

  sendPacket(6);
  receiveReply(1);

  s = (packet[0] == JUMP_SUCCEEDED) ? "Jump Success" : "Jump Fail";
  s.toCharArray(reply, sizeof(reply));
  mqttPublishReply(reply);
}

void Send_CMD_Erase_Flash() {
  char reply[32];
  String s;

  packet[0] = 5;
  packet[1] = 0x13;
  *((uint32_t*)(packet + 2)) = calculateCRC32(packet, 2);

  sendPacket(6);
  receiveReply(1);

  s = (packet[0] == ERASE_SUCCEEDED) ? "Erase Success" : "Erase Unsuccess";
  s.toCharArray(reply, sizeof(reply));
  mqttPublishReply(reply);
}

void Send_CMD_Upload_Application() {
  // Télécharge d'abord le binaire depuis Firebase Storage
  if (!firebaseDownloadApplication("Application.bin", LOCAL_UPDATE_PATH, fbdo)) {
    mqttPublishReply("DownloadFail");
    return;
  }

  File file = LittleFS.open(LOCAL_UPDATE_PATH, "r");
  if (!file) {
    mqttPublishReply("OpenFileFail");
    return;
  }

  uint16_t addressCounter = 0;
  bool isFailed = false;

  while (file.available()) {
    digitalWrite(STATUS_LED_PIN, !digitalRead(STATUS_LED_PIN)); // toggle LED

    uint8_t dataLen = 64;
    packet[0] = 74;
    packet[1] = 0x14;

    // Adresse d'écriture flash (exemple) : 0x08008000 + counter * 0x40
    uint32_t writeAddr = 0x08008000 + (0x40UL * addressCounter);
    memcpy(packet + 2, &writeAddr, sizeof(writeAddr));
    packet[6] = dataLen;

    // lecture 64 octets du fichier
    for (uint8_t i = 0; i < dataLen; i++) {
      if (file.available())
        packet[7 + i] = file.read();
      else
        packet[7 + i] = 0xFF; // padding si fichier plus petit
    }

    // CRC sur les 71 premiers octets
    uint32_t crc = calculateCRC32(packet, 71);
    memcpy(packet + 71, &crc, sizeof(crc));

    sendPacket(75);
    receiveReply(1);

    if (packet[0] == WRITE_SUCCEEDED) {
      mqttPublishReply("Write Success");
    } else {
      isFailed = true;
      mqttPublishReply("Write Fail");
      break;
    }
    addressCounter++;
  }

  file.close();

  if (!isFailed)
    mqttPublishReply("Upload Success");
  else
    mqttPublishReply("Upload Fail");
}
