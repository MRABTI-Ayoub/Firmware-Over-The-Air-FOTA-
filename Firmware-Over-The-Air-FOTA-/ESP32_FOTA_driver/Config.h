/************************************************************************************************
 * Project : ESP32 FOTA over MQTT + Firebase Storage
 * Author  : Ayoub MRABTI
 * Date    : 2025
 * File    : config.h
 * Desc.   : Paramètres de configuration (WiFi, Firebase, MQTT, constantes bootloader)
 ***********************************************************************************************/

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ---------- WiFi ----------
static const char* WIFI_SSID     = "3gNAWoum";
static const char* WIFI_PASSWORD = "Ayoub_test0";

// ---------- Firebase ----------
static const char* FIREBASE_API_KEY = "Firebase_KEY";
static const char* FIREBASE_USER_EMAIL = "mrabtia";
static const char* FIREBASE_USER_PASSWORD = "Firebase_PASS";
static const char* FIREBASE_STORAGE_BUCKET = "Firebase_STORAGE_BUCKETID";

// ---------- MQTT ----------
static const char* MQTT_SERVER = "test.mosquitto.org";
static const uint16_t MQTT_PORT = 1883;
static const char* MQTT_CLIENT_ID = "ESPClient_Ayoub";
static const char* MQTT_TOPIC_COMMAND = "/FOTA/Boot";
static const char* MQTT_TOPIC_REPLY = "/FOTA/BootReply";

// ---------- Bootloader protocol constants ----------
#define NOT_ACKNOWLEDGE   0xAB
#define JUMP_SUCCEEDED    0x01
#define ERASE_SUCCEEDED   0x03
#define WRITE_SUCCEEDED   0x01

// ---------- Serial UART to STM32 ----------
#define BOOTLOADER_UART Serial2
#define BOOTLOADER_BAUD 115200

// ---------- Local file used to store downloaded binary ----------
#define LOCAL_UPDATE_PATH "/update.bin"

// ---------- LED pin (status) ----------
#define STATUS_LED_PIN 2

#endif // CONFIG_H
