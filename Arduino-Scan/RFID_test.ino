#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN 9
#define SS_PIN 10

MFRC522 mfrc522(SS_PIN, RST_PIN);

String lastUID = "";
unsigned long lastScanTime = 0;
const unsigned long cooldownMs = 1500; // Wait 1.5s before allowing the same tag again

void setup() {
  Serial.begin(9600);
  SPI.begin();
  mfrc522.PCD_Init();
  
  // Boost antenna gain to maximum (48 dB) for more reliable reads
  mfrc522.PCD_SetAntennaGain(mfrc522.RxGain_max);
}

void loop() {
  // Look for a tag
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  // Build UID string
  String uidString = "";
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    if (mfrc522.uid.uidByte[i] < 0x10) uidString += "0";
    uidString += String(mfrc522.uid.uidByte[i], HEX);
  }
  uidString.toUpperCase();

  // Only trigger if it's a different tag OR the cooldown has passed
  if (uidString != lastUID || (millis() - lastScanTime > cooldownMs)) {
    lastUID = uidString;
    lastScanTime = millis();

    Serial.println(uidString);
  }

  mfrc522.PCD_StopCrypto1(); // Reset reader state cleanly without locking the tag
}
