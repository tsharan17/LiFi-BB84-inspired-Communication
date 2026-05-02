#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define LED_PIN 23
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int bitDelay = 200;

// TX STATE
String message = "";
bool transmitting = false;
int indexChar = 0;

// BB84 KEY
int key[256];
int keyLen = 0;

void generateKey(int len) {
  randomSeed(42);
  keyLen = len * 8;

  for (int i = 0; i < keyLen; i++) {
    key[i] = random(0, 2);
  }

  Serial.println("Generated Key:");
  for (int i = 0; i < keyLen; i++) Serial.print(key[i]);
  Serial.println("\n");
}

byte encryptByte(byte data, int offset) {
  byte result = 0;

  for (int i = 0; i < 8; i++) {
    int bit = (data >> (7 - i)) & 1;
    int enc = bit ^ key[offset + i];
    result = (result << 1) | enc;
  }

  return result;
}

void sendBit(int b) {
  digitalWrite(LED_PIN, b);
  delay(bitDelay);
}

void sendChar(char c, int idx) {

  byte enc = encryptByte(c, idx * 8);

  // reduce serial spam
  Serial.print("TX: ");
  Serial.print(c);
  Serial.print(" -> ");
  Serial.println(enc, BIN);

  // START
  digitalWrite(LED_PIN, HIGH);
  delay(600);

  digitalWrite(LED_PIN, LOW);
  delay(120);

  for (int i = 7; i >= 0; i--) {
    sendBit((enc >> i) & 1);
  }

  delay(120);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  Wire.begin(21, 22);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  display.setTextColor(WHITE);
  display.setTextSize(1);

  Serial.println("Enter message:");
}

void loop() {

  // 🟢 TAKE INPUT
  if (Serial.available() && !transmitting) {
    message = Serial.readStringUntil('\n');

    indexChar = 0;
    transmitting = true;

    generateKey(message.length());

    Serial.println("--- START TX ---");
  }

  // 🔵 TRANSMIT STEP-BY-STEP
  if (transmitting) {

    if (indexChar < message.length()) {

      char c = message[indexChar];

      // OLED DISPLAY
      display.clearDisplay();
      display.setCursor(0, 0);
      display.println("TX:");

      display.setCursor(0, 12);
      display.println(message);

      int barWidth = map(indexChar + 1, 0, message.length(), 0, 120);
      display.drawRect(0, 24, 120, 6, WHITE);
      display.fillRect(0, 24, barWidth, 6, WHITE);

      display.display();

      sendChar(c, indexChar);

      indexChar++;
    }
    else {
      // send END
      sendChar('\n', indexChar);

      Serial.println("--- DONE ---\n");

      display.clearDisplay();
      display.setCursor(0, 0);
      display.println("TX DONE");
      display.display();

      transmitting = false;
    }
  }
}