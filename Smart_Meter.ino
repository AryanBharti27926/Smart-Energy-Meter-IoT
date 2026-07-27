#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Step 1: Define display dimensions & hardware pin assignments
const int SCREEN_WIDTH = 128;
const int SCREEN_HEIGHT = 64;

const int LOAD_SENSOR_PIN = A0; // Potentiometer simulating load current
const int RELAY_PIN = 8;        // Relay acting as main circuit breaker
const int BUZZER_PIN = 7;       // Alarm pin for overload warning

// Overload limit threshold in Watts
const int POWER_LIMIT_WATTS = 500; 

// Initialize OLED display object (-1 indicates no external reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
  // Configure digital pin modes
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // Default power state: Relay CLOSED (Power ON), Buzzer OFF
  digitalWrite(RELAY_PIN, HIGH);
  noTone(BUZZER_PIN); // Ensure alarm tone is OFF on boot

  // Initialize I2C OLED display at standard address 0x3C
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  
  // Disable auto-wrapping to prevent right-margin text clipping
  display.setTextWrap(false); 
}

void loop() {
  // Step 2: Read raw analog input value (0 to 1023)
  int rawAnalog = analogRead(LOAD_SENSOR_PIN);

  // Step 3: Calculate simulated Voltage, Current, and Power
  float voltage = 230.0;                       // Fixed nominal AC voltage (230V)
  float current = (rawAnalog / 1023.0) * 3.0;  // Maps to 0.0A - 3.0A load current
  float power = voltage * current;             // Power formula: P = V * I

  // Clear screen buffer for fresh frame rendering
  display.clearDisplay();

  // Step 4: Evaluate power against safety threshold limit
  if (power > POWER_LIMIT_WATTS) {
    // --- OVERLOAD STATE (> 500W) ---
    digitalWrite(RELAY_PIN, LOW);   // TRIP RELAY (Isolate load)
    tone(BUZZER_PIN, 1000);          // Sound smooth 1000 Hz Chime (A4 note) on Pin 7

    // Render Overload Warning on OLED
    display.setTextSize(2);
    display.setCursor(10, 4);
    display.print("OVERLOAD!");

    display.setTextSize(1);
    display.setCursor(0, 28);
    display.print("Breaker: TRIPPED");

    display.setCursor(0, 46);
    display.print("Power: ");
    display.print(power, 1);
    display.print(" W");

  } else {
    // --- NORMAL OPERATING STATE (<= 500W) ---
    digitalWrite(RELAY_PIN, HIGH);  // Keep Relay CLOSED
    noTone(BUZZER_PIN);             // Turn OFF alarm tone

    // Render Energy Meter Dashboard on OLED
    display.setTextSize(1);
    display.setCursor(16, 0);
    display.print("- ENERGY METER -");

    display.setCursor(0, 18);
    display.print("Voltage: ");
    display.print(voltage, 0);
    display.print(" V");

    display.setCursor(0, 32);
    display.print("Current: ");
    display.print(current, 2);
    display.print(" A");

    display.setCursor(0, 46);
    display.print("Power  : ");
    display.print(power, 1);
    display.print(" W");
  }

  // Push buffer contents to physical OLED screen
  display.display();
  delay(300); // Small refresh delay
}
