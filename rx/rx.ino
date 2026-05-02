#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define RX_PIN 25
#define EVE_PIN 4

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

int bitDelay = 200;

char received[64];
int rxIndex = 0;

// BB84 KEY
int key[256];
int keyLen = 0;

int totalBits = 0;
int errorBits = 0;

bool waitingPrinted = false;

// -------- KEY --------
void generateKey(int len) {
  randomSeed(42);
  keyLen = len * 8;

  for (int i = 0; i < keyLen; i++) {
    key[i] = random(0, 2);
  }

  Serial.println("Key Generated");
}

// -------- DECRYPT --------
byte decryptByte(byte data, int offset) {
  byte result = 0;

  for (int i = 0; i < 8; i++) {
    int bit = (data >> (7 - i)) & 1;
    int dec = bit ^ key[offset + i];
    result = (result << 1) | dec;
  }

  return result;
}

// -------- SIGNAL --------
int readStable() {
  int count = 0;
  for (int i = 0; i < 4; i++) {
    if (digitalRead(RX_PIN)) count++;
    delayMicroseconds(500);
  }
  return (count > 2) ? 1 : 0;
}

void setup() {
  Serial.begin(115200);

  pinMode(RX_PIN, INPUT);
  pinMode(EVE_PIN, INPUT_PULLUP);

  Wire.begin(21, 22);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

  display.setTextColor(WHITE);
  display.setTextSize(1);

  received[0] = '\0';

  Serial.println("RX READY");
}

void loop() {

  bool eve = (digitalRead(EVE_PIN) == LOW);

  // 🔴 WAIT FOR SIGNAL (NO SPAM)
  if (readStable() == 0) {

    if (!waitingPrinted) {
      Serial.println("Waiting for signal...");
      waitingPrinted = true;
    }

    delay(200);
    return;
  }

  waitingPrinted = false;
  Serial.println("\nSTART detected");

  delay(bitDelay * 1.2);

  while (readStable() == 1);
  delay(50);

  byte value = 0;

  Serial.println("Reading byte:");

  for (int i = 0; i < 8; i++) {

    delay(bitDelay);

    int bit = readStable();

    if (eve && random(0, 100) < 40) {
      bit = !bit;
      errorBits++;
      Serial.println("⚠ Eve flipped bit");
    }

    Serial.print(bit);
    value = (value << 1) | bit;
    totalBits++;
  }

  Serial.print("  -> Enc: ");
  Serial.println(value, BIN);

  // 🔴 END CHECK
  if ((char)value == '\n') {

    float errorRate = (totalBits == 0) ? 0 : (float)errorBits / totalBits;

    String status = (errorRate > 0.10) ? "EAVESDROPPED" : "SECURE";

    Serial.println("\n---- MESSAGE COMPLETE ----");
    Serial.print("Message: ");
    Serial.println(received);

    Serial.print("Error Rate: ");
    Serial.println(errorRate);

    Serial.print("Status: ");
    Serial.println(status);
    Serial.println("--------------------------\n");

    // OLED FINAL
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("RX:");
    display.println(received);

    display.setCursor(0, 24);
    display.println(status);

    display.display();

    delay(2000);

    // RESET
    rxIndex = 0;
    received[0] = '\0';
    totalBits = 0;
    errorBits = 0;

    return;
  }

  // 🔵 KEY INIT (first char only)
  if (rxIndex == 0) {
    generateKey(20);
  }

  // 🔵 DECRYPT LIVE
  char decrypted = decryptByte(value, rxIndex * 8);

  Serial.print("Decrypted: ");
  Serial.println(decrypted);

  // STORE
  if (rxIndex < 63) {
    received[rxIndex++] = decrypted;
    received[rxIndex] = '\0';
  }

  // 🔵 OLED LIVE
  display.clearDisplay();

  display.setCursor(0, 0);
  display.println("RX:");

  display.setCursor(0, 12);
  display.print(received);

  if (eve) {
    display.setCursor(0, 24);
    display.print("WARNING!");
  }

  display.display();
}