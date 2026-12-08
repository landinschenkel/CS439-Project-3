#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 d(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int SENSOR = A0;
const int DRY = 465;       // your dry/air reading
const int WET = 182;       // your wet/water reading
const int THRESHOLD = 40;  // % moisture below which the face is sad

void face(bool happy, int pct) {
  d.clearDisplay();
  d.drawCircle(64, 40, 22, SSD1306_WHITE);        // head
  d.fillCircle(55, 33, 2, SSD1306_WHITE);         // left eye
  d.fillCircle(73, 33, 2, SSD1306_WHITE);         // right eye

  if (happy) {
    d.drawCircleHelper(64, 42, 9, 0x0C, SSD1306_WHITE);  // smile
  } else {
    d.drawCircleHelper(64, 53, 9, 0x03, SSD1306_WHITE);  // frown
  }

  d.setTextSize(2);
  d.setTextColor(SSD1306_WHITE);
  d.setCursor(0, 0);
  d.print(pct);
  d.print("%");
  d.display();
}

void setup() {
  Serial.begin(9600);
  Wire.begin();

  // Retry every 2 seconds instead of freezing forever
  while (!d.begin(SSD1306_SWITCHCAPVCC, 0x3C) && !d.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
    Serial.println("OLED not found at 0x3C or 0x3D. Retrying...");
    delay(2000);
  }

  d.clearDisplay();
  d.display();
}

void loop() {
  int raw = analogRead(SENSOR);
  int pct = constrain(map(raw, DRY, WET, 0, 100), 0, 100);

  Serial.print("Raw A0: ");
  Serial.print(raw);
  Serial.print(" -> Moisture: ");
  Serial.print(pct);
  Serial.println("%");

  face(pct > THRESHOLD, pct);
  delay(5000);
}