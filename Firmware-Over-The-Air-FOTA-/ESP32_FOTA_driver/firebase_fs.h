#ifndef FIREBASE_FS_H
#define FIREBASE_FS_H

#include <Firebase_ESP_Client.h>

void firebaseInit();
bool firebaseDownloadApplication(const char* remotePath, const char* localPath, FirebaseData &fbdo);

#endif // FIREBASE_FS_H
