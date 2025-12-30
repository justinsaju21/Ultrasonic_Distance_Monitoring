# ESP32 Ultrasonic Sensor Dashboard

A comprehensive IoT project that interfaces an ESP32 with an ultrasonic sensor (HC-SR04) to measure distance and serves a feature-rich, interactive web dashboard. The device operates in Access Point (AP) mode, allowing you to connect directly to it and view real-time data without needing an external router.

## 🌟 Features

*   **Real-time Distance Monitoring**: Displays live distance readings from the ultrasonic sensor.
*   **Dual Unit Support**: Toggle between Metric (cm) and Imperial (ft/in) units instantly.
*   **Interactive Dashboard**:
    *   **Visual Distance Indicator**: A dynamic color scale with an arrow indicator visualizing (0 - 400cm).
    *   **Dark/Light Mode**: User-selectable themes persisted in the browser.
    *   **Soft Power Switch**: "Turn off" the sensor readings from the UI without unplugging the device.
*   **Standalone Operation**: Acts as its own WiFi Hotspot (Access Point).
*   **mDNS Support**: Access the device via `http://gatekeeper.local` instead of memorizing IP addresses.
*   **Responsive Design**: Looks great on both desktop and mobile devices.

## 🛠️ Hardware Requirements

1.  **ESP32 Development Board** (e.g., ESP32 DevKit V1)
2.  **Ultrasonic Sensor** (HC-SR04)
3.  **Jumper Wires** (Female-to-Male or Male-to-Male depending on your setup)
4.  **Breadboard** (Optional but recommended)
5.  **Micro-USB Cable** (for power and programming)

## 🔌 Wiring Guide

Connect the HC-SR04 Ultrasonic Sensor to the ESP32 as follows:

| HC-SR04 Pin | ESP32 Pin | Description |
| :--- | :--- | :--- |
| **VCC** | **VIN / 5V** | Power Supply (Note: HC-SR04 typically requires 5V) |
| **Trig** | **GPIO 16** | Trigger Pin (Output from ESP32) |
| **Echo** | **GPIO 17** | Echo Pin (Input to ESP32) |
| **GND** | **GND** | Ground Connection |

> **Note**: While the ESP32 is 3.3V logic, many users find the HC-SR04 (5V) works fine directly with 3.3V inputs for short periods. For a robust long-term solution, consider using a level shifter or a voltage divider (1kΩ/2kΩ resistors) on the Echo pin to step down 5V to 3.3V.

## 💻 Software Prerequisites

Before you begin, ensure you have the following installed:

1.  **Arduino IDE**: [Download here](https://www.arduino.cc/en/software).
2.  **ESP32 Board Support**:
    *   Open Arduino IDE -> File -> Preferences.
    *   Add this URL to "Additional Board Manager URLs": `https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`
    *   Go to Tools -> Board -> Boards Manager, search for **esp32**, and install "esp32 by Espressif Systems".
3.  **Libraries**:
    *   **ArduinoJson**: Go to Sketch -> Include Library -> Manage Libraries. Search for and install **ArduinoJson** (by Benoit Blanchon).

## 🚀 Installation & Setup

1.  **Clone or Download this Repository**:
    ```bash
    git clone <your-repo-url>
    ```
2.  **Open the Project**:
    *   Launch Arduino IDE.
    *   Open `Ultrasonic_Sensor.ino`.
3.  **Select Your Board**:
    *   Go to Tools -> Board and select your specific ESP32 model (e.g., "DOIT ESP32 DEVKIT V1").
    *   Select the correct COM port under Tools -> Port.
4.  **Upload the Code**:
    *   Click the **Upload** button (Right Arrow icon).
    *   *Tip: If the upload fails, try holding the "BOOT" button on your ESP32 when you see "Connecting..." in the console.*

## 📱 Usage Instructions

1.  **Power On**: Once uploaded, the ESP32 will start up.
2.  **Connect to WiFi**:
    *   On your phone or laptop, search for available WiFi networks.
    *   Connect to the network named: **ESP32-Ultrasonic**
    *   Password: **password123**
3.  **Open the Dashboard**:
    *   Open your web browser.
    *   Navigate to: **[http://gatekeeper.local](http://gatekeeper.local)**
    *   *Alternatively, if mDNS doesn't work on your device (common on some Androids/Windows configs), open the Serial Monitor (Baud Rate 115200) in Arduino IDE to see the specific IP address (usually `192.168.4.1`).*

## 📂 Project Structure

*   `Ultrasonic_Sensor.ino`: The main firmware file containing:
    *   **WiFi Setup**: Configures the software Access Point.
    *   **Web Server**: Handles HTTP requests and serves the HTML/CSS/JS dashboard.
    *   **Sensor Logic**: `readUltrasonicDistance()` function triggers the sensor and calculates distance based on time of flight.
    *   **API Handlers**: Endpoints like `/sensorData` and `/powerToggle` to communicate with the frontend.

## 🔧 Troubleshooting

*   **"Connecting..." Issue**: If the upload gets stuck, hold the **BOOT** button on the ESP32 until writing begins.
*   **Wrong Distance**: Ensure the sensor is not obstructed and is facing an open area. Check connections.
*   **Cannot access `gatekeeper.local`**: Use the direct IP address found in the Serial Monitor (usually **192.168.4.1**).
*   **Compilation Error**: Ensure you have installed the **ArduinoJson** library version 6 or higher.

## 📄 License

This project is open-source. Feel free to modify and use it for your own learning and applications.
