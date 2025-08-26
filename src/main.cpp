#include <Arduino.h>

// Select your modem
#define TINY_GSM_MODEM_SIM7600

#include <TinyGsmClient.h>

// Define modem serial pins (adjust as per your wiring)
#define MODEM_RX 16   // ESP32 RX <- A7672S TX
#define MODEM_TX 17   // ESP32 TX -> A7672S RX
HardwareSerial modemSerial(1);

// Initialize TinyGSM
TinyGsm modem(modemSerial);

void setup() {
  Serial.begin(115200);
  delay(3000);
  Serial.println("ESP32 with A7672S - SMS Test");

  // Start modem serial
  modemSerial.begin(115200, SERIAL_8N1, MODEM_RX, MODEM_TX);

  // Restart modem
  Serial.println("Restarting modem...");
  modem.restart();

  // Print modem info
  String modemInfo = modem.getModemInfo();
  Serial.print("Modem Info: ");
  Serial.println(modemInfo);

  // Unlock SIM with PIN if required
  // modem.simUnlock("1234");

  // Send SMS
  String number = "+919884162031";
  String message = "Hello from ESP32 + A7672S!";
  
  bool res = modem.sendSMS(number, message);
  if (res) {
    Serial.println("SMS sent successfully!");
  } else {
    Serial.println("SMS failed to send.");
  }
}

void loop() {
  // nothing here
}