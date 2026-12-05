
#include <SoftwareSerial.h>

// SoftwareSerial(RX, TX)
SoftwareSerial uartLink(10, 11);

const byte LED_PIN = 13;

const byte HEADER = 0xAA;
const byte FOOTER = 0x55;

byte calculateChecksum(byte cmd, byte data) {
  return cmd ^ data;
}

bool receivePacket(byte packet[5]) {
  if (!uartLink.available()) {
    return false;
  }

  byte first = uartLink.read();

  if (first != HEADER) {
    return false;
  }

  packet[0] = first;

  unsigned long start = millis();

  for (byte i = 1; i < 5; i++) {
    while (!uartLink.available()) {
      if (millis() - start > 100) {
        return false;
      }
    }

    packet[i] = uartLink.read();
  }

  if (packet[4] != FOOTER) {
    return false;
  }

  if (packet[3] != calculateChecksum(packet[1],
                                      packet[2])) {
    return false;
  }

  return true;
}

void sendResponse(byte cmd, byte data) {
  byte response[5];

  response[0] = HEADER;
  response[1] = cmd | 0x80;
  response[2] = data;
  response[3] = calculateChecksum(response[1],
                                  response[2]);
  response[4] = FOOTER;

  uartLink.write(response, 5);
}

void setup() {
  pinMode(LED_PIN, OUTPUT);

  Serial.begin(9600);
  uartLink.begin(9600);

  Serial.println("SLAVE INITIALIZED");
}

void loop() {
  byte packet[5];

  if (receivePacket(packet)) {

    byte command = packet[1];
    byte responseData = 0;

    Serial.print("Received command: 0x");
    Serial.println(command, HEX);

    switch (command) {

    case 0x01:
        digitalWrite(LED_PIN, HIGH);
        responseData = 1;
        break;

    case 0x02:
        digitalWrite(LED_PIN, LOW);
        responseData = 0;
        break;

    case 0x03:
        responseData = digitalRead(LED_PIN);
        break;

    case 0x04:
        responseData = 0x55;
        break;

    default:
        Serial.println("Invalid command received");
        break;
}

if (command >= 0x01 && command <= 0x04) {
    sendResponse(command, responseData);
    Serial.println("Response transmitted");
}

    sendResponse(command, responseData);

    Serial.println("Response transmitted");
  }
}
