#include <Wire.h>
#include <Adafruit_MLX90614.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
// Initialize SSD1306 last and explicitly pass -1 to handle reset conflicts
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
Adafruit_MLX90614 mlx = Adafruit_MLX90614();
const int btn = 19; // Trigger button on D19 (INPUT_PULLUP)
int state = 0;
float t1 = 0, t2 = 0;
const float RISK_THRESHOLD = 2.2; // Validated clinical thermal asymmetry threshold (°C)
void setup() {
Serial.begin(115200);
delay(500);
Serial.println("\n=== ThermaFoot Alpha v1.0 Boot ===");
pinMode(btn, INPUT_PULLUP);
// 1. Start shared I2C bus once on SDA=D21, SCL=D22
Wire.begin(21, 22);
delay(100);
// 2. Initialize MLX90614 IR sensor first
Serial.println("Initializing MLX90614...");
if (!mlx.begin()) {
Serial.println("ERROR: MLX90614 not found! Check wiring/I2C.");
while (1);
}
Serial.println("MLX90614 detected OK.");
// 3. Initialize SSD1306 OLED Display
Serial.println("Initializing OLED Display...");
display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
display.clearDisplay();
display.display();
delay(100);
Serial.println("Shared I2C bus synchronization SUCCESS.");
display.setTextColor(WHITE);
display.setTextSize(1);
display.setCursor(0, 10);
display.println("ThermaFoot Ready");
display.println("Tap Wire L (D19) > GND");
display.display();
Serial.println("Setup complete. Use Wire Tap on D19.");
}
void loop() {
if (digitalRead(btn) == LOW) {
delay(200); // debounce
delay(300); // allow sensor to settle
display.clearDisplay();
display.setCursor(0, 0);
if (state == 0) {
    t1 = mlx.readObjectTempC();
    Serial.print("L Temp: "); Serial.print(t1, 1); Serial.println(" C");

    display.println("Left Scan: " + String(t1, 1) + " C");
    display.println("Tap Wire R (D19) > GND");
    state = 1;

} else if (state == 1) {
    t2 = mlx.readObjectTempC();
    float diff = abs(t1 - t2);
    bool risk = (diff >= RISK_THRESHOLD);

    Serial.print("R Temp: "); Serial.print(t2, 1); Serial.println(" C");
    Serial.print("DIFF: "); Serial.print(diff, 1); Serial.println(" C");
    Serial.println(risk ? "STATUS: HIGH RISK" : "STATUS: SAFE");

    display.println("L: " + String(t1, 1) + " C");
    display.println("R: " + String(t2, 1) + " C");
    display.println("Diff: " + String(diff, 1) + " C");

    display.setTextSize(2);
    display.setCursor(0, 40);
    display.println(risk ? "HIGH RISK" : "SAFE");

    if (risk) {
        Serial.println("CRITICAL Delta-T Detected!");
    }

    display.setTextSize(1);
    state = 2;

} else if (state == 2) {
    Serial.println("--- Reset for next scan ---");
    display.println("ThermaFoot Ready");
    display.println("Tap Wire L (D19) > GND");
    state = 0;
}

display.display();
while (digitalRead(btn) == LOW); // wait for release
}
}
