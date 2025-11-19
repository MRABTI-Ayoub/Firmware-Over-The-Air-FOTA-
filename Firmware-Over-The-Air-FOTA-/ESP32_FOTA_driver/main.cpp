/***********************************************************************************************
 * main.cpp
 * Entrée principale du projet (équivalent main.c)
 * Auteur: Ayoub MRABTI
 ***********************************************************************************************/

#include <Arduino.h>
#include <WiFi.h>
#include <LittleFS.h>

#include "config.h"
#include "mqtt_client.h"
#include "firebase_fs.h"
#include "bootloader.h"

// Setup initialisation
void setup() {
  Serial.begin(115200);
  delay(100);

  pinMode(STATUS_LED_PIN, OUTPUT);
  digitalWrite(STATUS_LED_PIN, LOW);

  // Initialisation LittleFS
  if (!LittleFS.begin()) {
    Serial.println("LittleFS mount failed!");
  }

  // Connexion WiFi
  Serial.printf("Connecting to WiFi %s", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(300);
    if (millis() - start > 20000) {
      Serial.println("\nWiFi connect timeout");
      break;
    }
  }
  Serial.println();
  Serial.print("WiFi IP: ");
  Serial.println(WiFi.localIP());

  // Setup Firebase
  firebaseInit();

  // Setup MQTT
  mqttInit(*(Client*)nullptr); // wifi client géré en interne

  // Setup UART pour bootloader
  BOOTLOADER_UART.begin(BOOTLOADER_BAUD);
  Serial.println("Setup complete.");
}

void loop() {
  mqttLoop();  delay(10);
}
