#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include <PubSubClient.h>

void mqttInit(Client& netClient);
void mqttLoop();
void mqttPublishReply(const char* payload);
bool mqttConnected();
void mqttEnsureConnected();

#endif // MQTT_CLIENT_H
