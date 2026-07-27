# Smart-Energy-Meter-IoT
IoT Internship Project: Smart Power &amp; Energy Metering System with Overload Circuit Breaker
# Smart Power & Energy Metering System with Overload Circuit Breaker

**Project Topic:** IoT-Based Smart Circuit Breaker and Energy Monitor  
**Platform:** Arduino Uno R3  

## 📌 Project Overview
This project is an automated, real-time smart meter designed to monitor active power consumption and act as a fail-safe circuit breaker. If the electrical load exceeds a safe threshold (500 Watts), the system automatically cuts off the power to prevent electrical hazards and sounds an alarm. 

## ⚙️ Hardware Components
* Arduino Uno R3
* 0.96" I2C OLED Display (128x64)
* 5V Single-Channel Relay Module (Optocoupler Isolated)
* Active Buzzer (Triggering at 1000 Hz for high-visibility alert)
* 10kΩ Potentiometer (Used to simulate varying AC load currents)
* Breadboard and Jumper Wires

## 🚀 Core Features
1. **Live Telemetry:** Continuously calculates power using $P = V \times I$ (assuming standard 230V grid) and displays live Voltage, Current, and Wattage on the OLED.
2. **Automated Safety Trip:** If the calculated power exceeds 500W, the Arduino instantly sends a LOW signal to the relay, physically isolating the high-voltage load.
3. **Audible & Visual Alarms:** Triggers a sharp 1000 Hz buzzer alarm and flashes an "OVERLOAD!" warning on the display upon tripping.
4. **Galvanic Isolation:** The relay uses an internal optocoupler to protect the delicate 5V Arduino logic from high-voltage AC surges and Back-EMF.

## 💻 Arduino Source Code
The complete `.ino` file is uploaded in this repository. Ensure the following libraries are installed in the Arduino IDE before compiling:
* `Wire.h` (Built-in)
* `Adafruit_GFX.h`
* `Adafruit_SSD1306.h`

## 📊 Presentation
The detailed PowerPoint presentation (`.pptx`) detailing the system architecture, flowchart, and circuit design is attached to this repository.
