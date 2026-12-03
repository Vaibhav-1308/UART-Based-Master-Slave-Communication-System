
#include <SoftwareSerial.h>

// SoftwareSerial(RX, TX)
SoftwareSerial uartLink(10, 11);

const byte HEADER = 0xAA;
const byte FOOTER = 0x55;

const unsigned long RESPONSE_TIMEOUT = 300;

byte calculateChecksum(byte cmd, byte data) {
  return cmd ^ data;
}

void sendPacket(byte cmd, byte data) {
  byte packet[5];

  packet[0] = HEADER;
  packet[1] = cmd;
  packet[2] = data;
  packet[3] = calculateChecksum(cmd, data);
  packet[4] = FOOTER;

  uartLink.write(packet, 5);
}

bool receiveResponse(byte response[5]) {
  unsigned long start = millis();

  while (millis() - start < RESPONSE_TIMEOUT) {

    if (!uartLink.available()) {
      continue;
    }

    byte first = uartLink.read();

    if (first != HEADER) {
      continue;
    }

    response[0] = first;
    bool complete = true;

    for (byte i = 1; i < 5; i++) {
      while (!uartLink.available()) {
        if (millis() - start >= RESPONSE_TIMEOUT) {
          complete = false;
          break;
        }
      }

      if (!complete) {
        break;
      }

      response[i] = uartLink.read();
    }

    if (!complete) {
      return false;
    }

    if (response[4] == FOOTER &&
        response[3] == calculateChecksum(
          response[1], response[2])) {
      return true;
    }
  }

  return false;
}

bool sendCommand(byte cmd, byte data) {

  for (byte attempt = 1; attempt <= 3; attempt++) {

    Serial.print("Sending command, attempt ");
    Serial.println(attempt);

    sendPacket(cmd, data);

    byte response[5];

    if (receiveResponse(response)) {

      if (response[1] == (byte)(cmd | 0x80)) {

        Serial.print("ACK received. Data: ");
        Serial.println(response[2]);

        return true;
      }
    }

    Serial.println("No valid ACK. Retrying...");
  }

  Serial.println("COMMUNICATION FAILED");
  return false;
}

void setup() {
  Serial.begin(9600);
  uartLink.begin(9600);

  Serial.println("MASTER INITIALIZED");
  Serial.println("Enter command:");
  Serial.println("1 = LED ON");
  Serial.println("0 = LED OFF");
  Serial.println("s = GET STATUS");
  Serial.println("p = PING");
}

void loop() {

  if (Serial.available()) {

    char input = Serial.read();

    switch (input) {

      case '1':
        sendCommand(0x01, 0x01);
        break;

      case '0':
        sendCommand(0x02, 0x00);
        break;

      case 's':
        sendCommand(0x03, 0x00);
        break;

      case 'p':
        sendCommand(0x04, 0x00);
        break;

      default:
        break;
    }
  }
}
