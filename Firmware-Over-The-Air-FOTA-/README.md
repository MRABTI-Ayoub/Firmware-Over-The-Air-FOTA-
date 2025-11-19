
# 📄 **README.md — STM32 FOTA Project**

```markdown
#  STM32 Firmware Over-The-Air (FOTA) Update  
**Complete Embedded System Using STM32F4 + ESP32 + Node-RED + Firebase**

This project implements a full Firmware Over-The-Air (FOTA) update solution for STM32 microcontrollers using a custom bootloader.  
The STM32 communicates with an ESP32, while the ESP32 communicates with a Node-RED dashboard and fetches firmware files from Firebase.

 **Developed by: Ayoub Mrabti**



##  Table of Contents
1. [Workflow Overview](#workflow-overview)  
2. [System Architecture](#system-architecture)  
3. [Features](#features)  
4. [Components](#components)  
5. [Hardware Connections](#hardware-connections)  
6. [Setup](#setup)  
7. [Node-RED Commands](#node-red-commands)


---

#  Workflow Overview

1. The user selects a command from the Node-RED Dashboard.  
2. The ESP32 receives the command, appends extra parameters, calculates CRC, and sends it to the STM32 bootloader.  
3. The STM32 calculates the CRC to verify packet integrity.  
4. The STM32 bootloader performs the requested operation.  
5. Status/data is returned to the ESP32 → displayed on Node-RED Dashboard.

---

#  System Architecture

```

```
               Firebase (firmware.bin)
                          |
                          v
```

[Node-RED Dashboard] <----> [ESP32] <----> [STM32 Custom Bootloader]

```

###  Firebase  
Hosts the latest firmware version (.bin files)

###  Node-RED  
Simple interactive UI to send commands and view responses.

###  ESP32  
- Downloads firmware from Firebase/Supabase  
- Handles communication with Node-RED  
- Transfers firmware to STM32 (over UART)

###  STM32F4 Bootloader  
- Validates packets (CRC)  
- Writes firmware into Flash  
- Jumps to application

---

#  Features

- **Upload Application** (OTA firmware update)  
- **Erase Flash**  
- **Jump to Application**  
- **Get Chip ID**  
- **Read Protection Level (RDP)**  

---

#  Components

| Component | Description |
|----------|-------------|
| **STM32F4** | e.g., STM32F401/411 running custom bootloader |
| **ESP32** | Acts as bridge + OTA file downloader |
| **Node-RED** | Sends commands / displays logs |
| **Firebase** | Stores firmware files |

---

#  Hardware Connections

Communication between STM32F4 and ESP32 (UART):

| **STM32F4** | **ESP32** |
|-------------|-----------|
| PA9 (USART1 TX) | RX2 |
| PA10 (USART1 RX) | TX2 |
| GND | GND |

 All devices must share a **common ground**.

---

#  Setup

##  1. Install Node-RED  
Official guide: https://nodered.org/docs/getting-started/  
Import the flow: `node-red/flow.json`  



---

##  2. Flash the ESP32  
Using PlatformIO or Arduino IDE.  
Firmware folder: `/esp32-fota`

---

##  3. Flash the STM32 Bootloader  
Use **STM32CubeProgrammer** to flash the bootloader binary.

---

##  4. Generate the STM32 Application (.bin)  
Build your STM32 app using Keil uVision (or STM32CubeIDE) → export `.bin`.



---

##  5. Firebase Setup  
Upload new firmware versions to Firebase Storage.



---

##  6. Alternative Hosting: Supabase  
Free & easy alternative to Firebase.



---

# Node-RED Commands

Node-RED sends the following commands to ESP32 → STM32:

- **Upload Application**  
- **Erase Flash**  
- **Jump to Application**  
- **Get Chip ID**  
- **Read Protection Level**  

### Dashboard also includes:  
- **Status output area**  
- **Live feedback/log data**  

---

##  This README summarizes the complete FOTA workflow.
```

---


