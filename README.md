# IoT-Enabled Unauthorized Parking Detection System

## Overview
This study system proposes an innovative smart parking system based on NodeMCU (ESP8266) and Arduino UNO platforms, aimed at addressing secure and efficient parking management in educational institutions and organizations. 

The system implements:
- **Dual-Priority Scheduling Mechanism:** FCFS for regular users and priority-based scheduling for VIP users.
- **RFID Integration:** Identifies users and distinguishes between VIP and Regular users for automated charge deductions and allocations.
- **Real-Time Space Monitoring:** IoT connectivity through the NodeMCU to monitor actual parking slot availability, optimizing search times.
- **Enhanced Security:** A GSM module automatically sends SMS security alerts if unauthorized entry or parking access attempts are detected.

## Hardware Components Required
1. Arduino UNO
2. NodeMCU (ESP8266)
3. RFID Scanner (MFRC522) with tags
4. GSM Module (SIM800L or SIM900)
5. 2x IR Sensors (for Slot 1 and Slot 2)
6. 1x Servo Motor (Gate barrier)
7. Jumper Wires & Power Supply

## Project Structure
- `/Arduino_UNO/Arduino_UNO.ino` - The primary codebase controlling the peripherals, processing RFID data, authenticating VIP/Regular users, sending GSM alerts for unauthorized usage, and counting parking spaces via IR sensors.
- `/NodeMCU_ESP8266/NodeMCU_ESP8266.ino` - Acts as the IoT gateway. Receives parking availability and user authentication state from the Arduino via Serial and pushes the data to an IoT Server (like ThingSpeak).

## Setup Instructions

### 1. Arduino Configuration
1. Open `Arduino_UNO.ino` in the Arduino IDE.
2. Ensure you install the `MFRC522` library (by GithubCommunity).
3. Update `vipTag`, `regularTag`, and `adminPhone` with your own test data inside the sketch.
4. Upload to Arduino UNO.

### 2. NodeMCU (ESP8266) Configuration
1. Open `NodeMCU_ESP8266.ino` in the Arduino IDE.
2. Select "NodeMCU 1.0 (ESP-12E Module)" under tools.
3. Replace `YOUR_WIFI_SSID` and `YOUR_WIFI_PASSWORD` with your router's info.
4. If using ThingSpeak, create an account, make a channel with 1 field, and insert your Write API Key by replacing `YOUR_THINGSPEAK_WRITE_API_KEY`.
5. Upload to NodeMCU.

### 3. Wiring Communication
- Connect the **TX** pin of the Arduino UNO to the **RX** pin of the NodeMCU.
- Connect the **RX** pin of the Arduino UNO to the **TX** pin of the NodeMCU.
- Connect the **GND** of both boards together.
- Connect sensors based on the defined pins in the Arduino file.
  
*(Note: Because the Arduino uses 5V logic and the NodeMCU uses 3.3V logic, using a logic level converter between the TX of the Arduino and RX of the NodeMCU is recommended to avoid damaging the NodeMCU).*

## How it Works
- The system defaults to closing the gate.
- When an RFID tag is tapped, the **Arduino UNO** reads it. 
  - If it's a **VIP**, the gate opens unconditionally.
  - If it's a **Regular User**, it checks the IR sensors for available space. If space > 0, the gate opens. If full, it denies entry.
  - If it's an **unregistered** tag, the GSM module sends an SMS alerting the owner of unauthorized access.
- At any change in capacity, the Arduino transmits the current slot availability over Serial to the **NodeMCU**, which triggers an HTTP POST request to the cloud framework (ThingSpeak), displaying your dashboard remotely.
