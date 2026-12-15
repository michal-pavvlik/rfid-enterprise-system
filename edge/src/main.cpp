#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include <EEPROM.h>

#define SS_PIN 10
#define RST_PIN 5
#define GREEN_LED_PIN 3
#define RED_LED_PIN 2

MFRC522 rfid(SS_PIN, RST_PIN);

void setup() {
  for (int i = 0 ; i < EEPROM.length() ; i++) {
    EEPROM.write(i, 0);
  }
  int id_gate = 1;
  EEPROM.put(0, id_gate);

  Serial.begin(9600);
  SPI.begin(); // init SPI bus
  rfid.PCD_Init(); // init MFRC522
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);

  Serial.println("RFID reader ready");
}

void loop() {
  if (rfid.PICC_IsNewCardPresent()) { // new tag is available
    if (rfid.PICC_ReadCardSerial()) { // NUID has been readed
      MFRC522::PICC_Type piccType = rfid.PICC_GetType(rfid.uid.sak);
      
      // print NUID in Serial Monitor in the hex format
      String scanned_uid = "";
      String pass_uid = "adb3393";

      for (int i = 0; i < rfid.uid.size; i++){
        scanned_uid += String(rfid.uid.uidByte[i], HEX);
      }

      int gate_id = 0;
      int eeAddress = 0;
      EEPROM.get(eeAddress, gate_id);
      
      Serial.println(gate_id);
      Serial.println(scanned_uid);

      if(scanned_uid == pass_uid){
        digitalWrite(GREEN_LED_PIN, HIGH);
        delay(1000);
        digitalWrite(GREEN_LED_PIN, LOW);
      }
      if(scanned_uid != pass_uid){
        digitalWrite(RED_LED_PIN, HIGH);
        delay(1000);
        digitalWrite(RED_LED_PIN, LOW);
      }

      rfid.PICC_HaltA(); // halt PICC
      rfid.PCD_StopCrypto1(); // stop encryption on PCD
    }
  }
}

//TODO test http request via writing on serial port key rfid with access gate id separated with space