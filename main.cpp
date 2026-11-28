#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const char NAME[] = "X";

#define OLED_ADDR 0x3C
#define I2C_FAST  400000UL
#define I2C_SLOW  100000UL

Adafruit_SSD1306 d(128, 64, &Wire, -1, I2C_FAST, I2C_SLOW);

#define N_CONF 14
struct Conf { int8_t x; int8_t y; };
Conf conf[N_CONF];

#define N_CAND 3
const int8_t cand_x[N_CAND] = { 56, 64, 72 };

uint16_t rs = 0xACE1;
uint8_t rnd8() {
  rs ^= (rs << 7);
  rs ^= (rs >> 9);
  rs ^= (rs << 8);
  return (uint8_t)rs;
}
int8_t rnd_range(int8_t lo, int8_t hi) {
  return lo + (int8_t)(rnd8() % (uint8_t)(hi - lo + 1));
}

void drawCake(bool flame) {
  d.drawLine(40, 61, 88, 61, WHITE);
  d.drawLine(42, 62, 86, 62, WHITE);
  d.drawRect(44, 44, 40, 16, WHITE);
  for (int x = 46; x <= 82; x += 4) d.drawPixel(x, 43, WHITE);

  for (int i = 0; i < N_CAND; i++) {
    d.drawLine(cand_x[i], 37, cand_x[i], 43, WHITE);
    if (flame) {
      d.drawLine(cand_x[i], 33, cand_x[i], 36, WHITE);
      d.drawPixel(cand_x[i] - 1, 36, WHITE);
      d.drawPixel(cand_x[i] + 1, 36, WHITE);
    } else {
      d.drawPixel(cand_x[i], 34, WHITE);
      d.drawPixel(cand_x[i], 36, WHITE);
    }
  }
}

void updateConfetti() {
  for (int i = 0; i < N_CONF; i++) {
    conf[i].y += 1 + (rnd8() & 1);
    if (conf[i].y > 63) {
      conf[i].y = 28;
      conf[i].x = rnd_range(0, 127);
    }
  }
}

void setup() {
  if (!d.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    pinMode(LED_BUILTIN, OUTPUT);
    for (;;) {
      digitalWrite(LED_BUILTIN, HIGH); delay(200);
      digitalWrite(LED_BUILTIN, LOW);  delay(200);
    }
  }
  d.clearDisplay();
  d.display();

  for (int i = 0; i < N_CONF; i++) {
    conf[i].x = rnd_range(0, 127);
    conf[i].y = rnd_range(28, 63);
  }
}

uint32_t lastFrame = 0;

void loop() {
  uint32_t now = millis();
  if (now - lastFrame < 80) return;
  lastFrame = now;

  updateConfetti();
  bool flame = (now / 150) & 1;

  d.clearDisplay();

  d.setTextSize(1);
  d.setTextColor(WHITE);
  d.setCursor(22, 0);
  d.print(F("Happy Birthday"));

  int8_t nameX = (int8_t)((128 - (int8_t)strlen(NAME) * 12) / 2);
  d.setTextSize(2);
  d.setCursor(nameX, 12);
  d.print(NAME);

  drawCake(flame);

  for (int i = 0; i < N_CONF; i++) {
    if (conf[i].y >= 0 && conf[i].y <= 63)
      d.drawPixel(conf[i].x, conf[i].y, WHITE);
  }

  d.display();
}
