# SS2026_Advanced_Embedded_Systems_lab_team_B6-
Industrial IoT Machine Health Monitoring System
This project is a simple Industrial IoT system that monitors machine health in real time using multiple sensors connected to Arduino-based devices. The data is sent over Wi-Fi to a central server running on a Raspberry Pi, where it is processed, stored, and displayed on a live dashboard.
The idea is to simulate how real factories monitor machines for early signs of failure, overheating, gas leaks, or abnormal vibration.

What this project does:
Each “machine” in the system has a small sensor node built with an Arduino. These nodes constantly collect data like temperature, vibration, gas levels, sound, and electrical current.
The data is sent over Wi-Fi using MQTT to a Raspberry Pi, which acts as the central hub. From there, everything is visualized on a web dashboard and can trigger alerts if something goes wrong.

System idea (simple flow):

Sensors → Arduino (Wi-Fi node) → MQTT → Raspberry Pi → Dashboard + Alerts

Hardware we’ll need:
Main devices
Arduino Uno WiFi Rev2 (one per machine/node)
Raspberry Pi 4 (acts as the server / broker)
Sensors
 Temperature & humidity sensor (DHT11 / DHT22)
 Vibration sensor (MPU6050 accelerometer/gyro)
 Gas / smoke sensor (MQ-2)
 Sound sensor (KY-038)
 Current sensor (SCT-013)


Software used:
Arduino IDE (to program the Arduino boards)
Mosquitto MQTT Broker (for communication between devices)
Python (data handling on Raspberry Pi)
Node.js / Flask (for backend server)
HTML, CSS, JavaScript (for dashboard)
SQLite or InfluxDB (to store sensor data)

How communication works:
The system uses MQTT, which is a lightweight messaging protocol made for IoT devices.
Each sensor sends data to a topic like:

factory/machine1/temperature
factory/machine1/vibration
factory/machine2/gas

The Raspberry Pi listens to these messages and processes them in real time.

Main features:

Live sensor monitoring
Wireless data transmission via Wi-Fi
Central data collection on Raspberry Pi
Web dashboard for visualization
Alert system for abnormal values
Alerts

If something goes wrong (like overheating or gas leak), the system can:

Send email alerts
Trigger Telegram bot messages
Show warnings on the dashboard

Mobile-friendly layout
