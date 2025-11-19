#include "firebase_fs.h"
#include "config.h"
#include <LittleFS.h>
#include <addons/TokenHelper.h>

FirebaseData fbdo; // instance used by the module
FirebaseAuth auth;
FirebaseConfig config;

// callback pour suivi du téléchargement
void fcsDownloadCallback(FCS_DownloadStatusInfo info) {
  if (info.status == firebase_fcs_download_status_init) {
    Serial.printf("Downloading %s (%d bytes) to %s\n", info.remoteFileName.c_str(), info.fileSize, info.localFileName.c_str());
  } else if (info.status == firebase_fcs_download_status_download) {
    Serial.printf("Downloaded %d%s, Elapsed %d ms\n", (int)info.progress, "%", info.elapsedTime);
  } else if (info.status == firebase_fcs_download_status_complete) {
    Serial.println("Download completed");
  } else if (info.status == firebase_fcs_download_status_error) {
    Serial.printf("Download failed: %s\n", info.errorMsg.c_str());
  }
}

void firebaseInit() {
  // Configure Firebase
  config.api_key = FIREBASE_API_KEY;
  auth.user.email = FIREBASE_USER_EMAIL;
  auth.user.password = FIREBASE_USER_PASSWORD;
  config.token_status_callback = tokenStatusCallback;

  // Buffer sizes (optionnel, adapt selon mémoire)
  Firebase.reconnectNetwork(true);
  fbdo.setBSSLBufferSize(4096, 1024);
  config.fcs.download_buffer_size = 2048;

  Firebase.begin(&config, &auth);

  if (!LittleFS.begin()) {
    Serial.println("LittleFS mount failed");
  }
}

// Télécharge le fichier remotePath depuis Firebase Storage vers localPath (LittleFS ou flash)
bool firebaseDownloadApplication(const char* remotePath, const char* localPath, FirebaseData &fbdoRef) {
  if (!Firebase.ready()) {
    Serial.println("Firebase not ready");
    return false;
  }

  Serial.printf("Requesting download: %s -> %s\n", remotePath, localPath);

  if (!Firebase.Storage.download(&fbdoRef, FIREBASE_STORAGE_BUCKET, remotePath, localPath, mem_storage_type_flash, fcsDownloadCallback)) {
    Serial.printf("Firebase download error: %s\n", fbdoRef.errorReason().c_str());
    return false;
  }

  return true;
}
