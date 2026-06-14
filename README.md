
# Wireless Bluetooth Robot Car using Arduino

## 📌 Description
A smartphone-controlled robot car built using Arduino UNO, Bluetooth 
module, and motor driver. The car is controlled wirelessly via a mobile 
app and can detect obstacles using an ultrasonic sensor.

## 🛠️ Components Used
- Arduino UNO
- HC-05 Bluetooth Module
- L298N Motor Driver
- 4x DC Motors + Wheels
- Ultrasonic Sensor (HC-SR04)
- 9V Battery
- Chassis Frame
- Jumper Wires

## ⚙️ How It Works
1. Smartphone app sends commands via Bluetooth
2. HC-05 receives signal and passes to Arduino
3. Arduino processes command and controls motors via L298N
4. Ultrasonic sensor detects obstacles and stops the car

## 📊 Features
- Full wireless control (Forward / Backward / Left / Right)
- Obstacle detection & auto-stop
- Range: ~10 meters Bluetooth range
- Controlled via free Android app
