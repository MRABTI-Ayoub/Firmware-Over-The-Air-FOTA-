#include "mqtt_client.h"
#include "config.h"
#include "bootloader.h"
#include <WiFi.h>

// Expose a global PubSubClient (internally)
static WiFiClient wifiClient;
static PubSubClient mqtt(wifiClient);

// local forward
static void onMqttMessage(char* topic, byte* payload, unsigned int length);

void mqttInit(Client& netClient) {
  // Use WIFI client (or passed client)
  mqtt.setClient(wifiClient);
  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setCallback(onMqttMessage);
}

bool mqttConnected() {
  return mqtt.connected();
}

void mqttEnsureConnected() {
  if (mqtt.connected()) return;

  Serial.print("Attempting MQTT connection...");
  while (!mqtt.connected()) {
    if (mqtt.connect(MQTT_CLIENT_ID)) {
      Serial.println("connected to MQTT");
      mqtt.subscribe(MQTT_TOPIC_COMMAND);
    } else {
      Serial.printf("failed, rc=%d. retry in 5s\n", mqtt.state());
      delay(5000);
    }
  }
}

void mqttLoop() {
  mqttEnsureConnected();
  mqtt.loop();
}

void mqttPublishReply(const char* payload) {
  if (mqtt.connected()) {
    mqtt.publish(MQTT_TOPIC_REPLY, payload, false);
  } else {
    Serial.println("MQTT not connected: reply not sent");
  }
}

/* ---- MQTT message callback ----
   Format attendu : premier octet = commande ASCII ('G','R','J','E','U')
*/
static void onMqttMessage(char* topic, byte* payload, unsigned int length) {
  if (length == 0) return;

  uint8_t cmd = payload[0];
  Serial.printf("MQTT RX [%s] cmd=0x%02X ('%c')\n", topic, cmd, cmd);

  switch (cmd) {
    case 'G': Send_CMD_Read_CID();               break;
    case 'R': Send_CMD_Read_Protection_Level();  break;
    case 'J': Send_CMD_Jump_To_Application();    break;
    case 'E': Send_CMD_Erase_Flash();            break;
    case 'U': Send_CMD_Upload_Application();     break;
    default:
      Serial.printf("Unknown command: %c\n", cmd);
      mqttPublishReply("UnknownCmd");
      break;
  }
}
