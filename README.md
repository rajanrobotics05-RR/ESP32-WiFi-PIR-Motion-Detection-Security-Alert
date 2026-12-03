ESP32 Wi-Fi PIR Motion Detection & Security Alert

Rajan Robotics | ESP32 Project 07

Overview

This project demonstrates a simple Wi-Fi-based motion detection and security alert system using an ESP32 DevKit V1 and an HC-SR501 PIR sensor.

The PIR sensor detects movement in its surroundings. When motion is detected, the ESP32 activates an LED and buzzer. A real-time web dashboard allows users to monitor the motion status and event count from a smartphone.

The ESP32 operates as a Wi-Fi Access Point, so an external internet connection is not required.

Features

- PIR-based motion detection
- Automatic LED indication
- Audible buzzer alert
- Wi-Fi access point hosted by ESP32
- Smartphone-accessible web dashboard
- Live motion status
- Motion event counter
- Last motion time in seconds
- No internet connection required

Components Required

Component| Quantity
ESP32 DevKit V1| 1
HC-SR501 PIR sensor| 1
LED| 1
220Ω resistor| 1
Active buzzer module| 1
Breadboard| 1
Jumper wires| As required

Circuit Connections

Component| ESP32 Pin
PIR VCC| VIN / 5V
PIR GND| GND
PIR OUT| GPIO 27
LED (through 220Ω resistor)| GPIO 18
Buzzer signal| GPIO 19
Buzzer GND| GND

Important: Connect the LED cathode to GND. Verify the buzzer module's voltage and current requirements. Use a transistor driver for a buzzer that exceeds safe GPIO current. Ensure the PIR output voltage does not exceed 3.3V at the ESP32 input.

Working Principle

1. The PIR sensor detects changes in infrared radiation caused by movement.
2. The sensor output becomes HIGH when motion is detected.
3. ESP32 reads the sensor signal on GPIO 27.
4. The LED and buzzer are activated.
5. ESP32 increments the motion event counter when a new motion event begins.
6. The web dashboard updates the motion status and event count.

Wi-Fi Configuration

Parameter| Value
Wi-Fi SSID| Rajan_Robotics
Password| RR123456
ESP32 IP Address| 192.168.4.1
Dashboard URL| http://192.168.4.1

Arduino IDE Setup

1. Install the ESP32 board package in Arduino IDE.
2. Select ESP32 Dev Module.
3. Connect ESP32 to your computer using USB.
4. Open "ESP32_PIR_Motion_Security.ino".
5. Select the correct COM port.
6. Upload the program.
7. Open Serial Monitor at 115200 baud.

How to Use

1. Power up the ESP32.
2. Allow the PIR sensor approximately 30 seconds to stabilize.
3. Connect a smartphone to the "Rajan_Robotics" Wi-Fi network.
4. Open "http://192.168.4.1" in a browser.
5. Move in front of the PIR sensor.
6. Observe the motion alert, LED, buzzer and event counter.

Applications

- Basic home security demonstrations
- Room occupancy monitoring
- Motion-activated lighting
- Classroom IoT demonstrations
- Entry detection prototypes

Learning Outcomes

- Digital input interfacing
- PIR sensor operation
- ESP32 GPIO control
- Wi-Fi Access Point configuration
- Web server implementation
- JSON data communication
- Real-time monitoring

Future Improvements

- Motion event history with timestamps
- Password-protected dashboard
- Adjustable buzzer alarm
- Telegram or mobile notifications using an internet-connected network
- Data logging and cloud integration

Project Information

Project: ESP32 Project 07
Developed by: Rajan Robotics
Category: ESP32 | IoT | Embedded Systems
Hardware: ESP32 DevKit V1

Vision to Reality – Rajan Robotics

![ESP32 PIR Motion Detection Security Alert](ESP32-WiFi-PIR-Motion-Detection-Security-Alert.png)
