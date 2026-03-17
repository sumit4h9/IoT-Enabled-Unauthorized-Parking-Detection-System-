#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>
#include <SoftwareSerial.h>

// --- PIN DEFINITIONS ---
#define RST_PIN         9          
#define SS_PIN          10         
#define IR_SLOT_1       4
#define IR_SLOT_2       5
#define SERVO_PIN       6
#define GSM_TX          7
#define GSM_RX          8

MFRC522 mfrc522(SS_PIN, RST_PIN);  // Create MFRC522 instance
Servo gateServo;
SoftwareSerial gsmSerial(GSM_TX, GSM_RX); // RX, TX for GSM

// --- SYSTEM VARIABLES ---
int totalSlots = 2;
int availableSlots = 2;
int slot1State = 0;
int slot2State = 0;

// Update with your actual RFID Tag UIDs
String vipTag = "A1 B2 C3 D4"; 
String regularTag = "E5 F6 G7 H8";

// Owner/Admin Phone number for unauthorized alerts
String adminPhone = "+1234567890"; 

void setup() {
  Serial.begin(9600);        // Hardware serial for NodeMCU communication/Debugging
  gsmSerial.begin(9600);     // Software serial for GSM
  SPI.begin();               // Init SPI bus
  mfrc522.PCD_Init();        // Init MFRC522
  
  pinMode(IR_SLOT_1, INPUT);
  pinMode(IR_SLOT_2, INPUT);
  
  gateServo.attach(SERVO_PIN);
  gateServo.write(0); // Close gate initially

  Serial.println("System Initialized.");
  delay(2000);
}

void loop() {
  checkParkingSlots();
  
  // Look for new RFID cards
  if (!mfrc522.PICC_IsNewCardPresent()) {
    return;
  }
  // Select one of the cards
  if (!mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Read RFID UID
  String content = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
     content.concat(String(mfrc522.uid.uidByte[i] < 0x10 ? " 0" : " "));
     content.concat(String(mfrc522.uid.uidByte[i], HEX));
  }
  content.toUpperCase();
  String scannedTag = content.substring(1);
  
  // Process the scanned tag
  processUser(scannedTag);
  
  // Halt PICC
  mfrc522.PICC_HaltA();
}

void processUser(String tag) {
  if (tag == vipTag) {
    Serial.println("USER:VIP");
    openGate();
    // In a real system, deduct charge from VIP account server-side
  } 
  else if (tag == regularTag) {
    if (availableSlots > 0) {
      Serial.println("USER:REGULAR");
      openGate();
      // Deduct regular charge
    } else {
      Serial.println("STATUS:FULL_FOR_REGULAR");
    }
  } 
  else {
    Serial.println("USER:UNAUTHORIZED");
    sendSMSAlert("Unauthorized Parking Entry Attempt Detected!");
  }
}

void checkParkingSlots() {
  slot1State = digitalRead(IR_SLOT_1); // 0 if car present, 1 if empty (depends on IR sensor)
  slot2State = digitalRead(IR_SLOT_2);
  
  int currentAvailable = 0;
  if(slot1State == HIGH) currentAvailable++;
  if(slot2State == HIGH) currentAvailable++;
  
  if(currentAvailable != availableSlots) {
    availableSlots = currentAvailable;
    // Send updated data to NodeMCU via Serial -> Format: SLOTS:X
    Serial.print("SLOTS:");
    Serial.println(availableSlots);
  }
}

void openGate() {
  gateServo.write(90); // Open gate
  delay(5000);         // Keep open for 5 seconds
  gateServo.write(0);  // Close gate
}

void sendSMSAlert(String message) {
  gsmSerial.println("AT+CMGF=1"); // Set SMS to Text Mode
  delay(100);
  gsmSerial.println("AT+CMGS=\"" + adminPhone + "\""); 
  delay(100);
  gsmSerial.println(message); // SMS Content
  delay(100);
  gsmSerial.println((char)26); // ASCII code for CTRL+Z to send
  delay(1000);
}
