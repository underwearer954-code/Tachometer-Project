// RPM Pattern Lab: USB BENCH receiver, not the motorcycle tachometer sketch.
// Arduino IDE: install "Adafruit NeoPixel". Select your existing board and port.
#include <Adafruit_NeoPixel.h>

constexpr uint8_t DATA_PIN = 6;  // Change if your matrix DIN uses another pin.
constexpr uint8_t PIXEL_COUNT = 64;
constexpr uint8_t BRIGHTNESS_CAP = 16; // 0–255. Keep low for the bench supply.
constexpr uint32_t LINK_TIMEOUT_MS = 1500;
Adafruit_NeoPixel matrix(PIXEL_COUNT, DATA_PIN, NEO_GRB + NEO_KHZ800);

uint8_t rgb[PIXEL_COUNT * 3];
uint16_t bytesReceived = 0;
int8_t highNibble = -1;
bool receiving = false;
bool live = false;
uint32_t lastFrame = 0;

int8_t fromHex(char c) {
  if (c >= '0' && c <= '9') return c - '0';
  if (c >= 'a' && c <= 'f') return c - 'a' + 10;
  if (c >= 'A' && c <= 'F') return c - 'A' + 10;
  return -1;
}

void setup() {
  Serial.begin(115200);
  matrix.begin();
  matrix.setBrightness(BRIGHTNESS_CAP);
  matrix.clear();
  matrix.show();
}

void loop() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '?') {
      receiving = false;
      Serial.println(F("RPM-LAB/1"));
    } else if (c == '!') {
      receiving = true;
      bytesReceived = 0;
      highNibble = -1;
    } else if (receiving && c == '\n') {
      if (bytesReceived == sizeof(rgb) && highNibble < 0) {
        for (uint8_t i = 0; i < PIXEL_COUNT; ++i) {
          uint16_t p = i * 3;
          matrix.setPixelColor(i, rgb[p], rgb[p + 1], rgb[p + 2]);
        }
        matrix.show();
        lastFrame = millis();
        live = true;
      }
      receiving = false;
    } else if (receiving) {
      int8_t nibble = fromHex(c);
      if (nibble < 0 || bytesReceived >= sizeof(rgb)) {
        receiving = false;
      } else if (highNibble < 0) {
        highNibble = nibble;
      } else {
        rgb[bytesReceived++] = (highNibble << 4) | nibble;
        highNibble = -1;
      }
    }
  }
  if (live && (uint32_t)(millis() - lastFrame) >= LINK_TIMEOUT_MS) {
    matrix.clear();
    matrix.show();
    live = false;
  }
}

