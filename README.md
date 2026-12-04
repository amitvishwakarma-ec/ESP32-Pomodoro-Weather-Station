# ⏱️ ESP32 Pomodoro & Weather Station

A compact, breadboard-based hostel desk companion built with **ESP32**, **0.96" I2C OLED**, and **DHT22**. It combines a physical Pomodoro study timer (25 min study / 5 min break) with live room temperature and humidity monitoring—all on a single screen.

<p align="center">
  <img src="overview.jpg" alt="Desk Setup" width="650"/>
</p>

---

## ✨ Features
- **All-in-One OLED Dashboard:** Displays current mode (`STUDY MODE` / `BREAK TIME`), timer status (`[RUN]` / `[PAUS]`), countdown clock, and live temperature (°C) & humidity (%).
- **2-Button Physical Controls (No External Resistors):** Uses ESP32 internal pull-ups (`INPUT_PULLUP`) for clean breadboard wiring.
  - **Button 1 (GPIO 18):** Start / Pause timer
  - **Button 2 (GPIO 19):** Short press to switch Work/Break mode | Long press (1.5s) to reset timer
- **Live Environmental Monitoring:** Updates temperature and humidity every 5 seconds using the DHT22 sensor.

---

## 🛠️ Components Used
- **Microcontroller:** 30-pin ESP32 Development Board
- **Display:** 0.96" I2C OLED (SSD1306, 128×64)
- **Sensor:** DHT22 Temperature & Humidity Sensor
- **Input:** 2× 4-Pin Tactile Push Buttons
- **Prototyping:** 830-Point Breadboard & U-Shape Jumper Wires

---

## 🔌 Pinout & Wiring

| Component | Pin | ESP32 Pin |
| :--- | :--- | :--- |
| **0.96" OLED (I2C)** | VCC / GND | `3.3V` / `GND` |
| | SCL / SDA | `GPIO 22` / `GPIO 21` |
| **DHT22 Sensor** | VCC / GND | `3.3V` / `GND` |
| | DATA | `GPIO 4` |
| **Button 1** *(Start/Pause)* | Signal / GND | `GPIO 18` / `GND` |
| **Button 2** *(Mode/Reset)* | Signal / GND | `GPIO 19` / `GND` |

### 📸 Hardware Gallery

| Top-Down Wiring | OLED Close-Up |
| :---: | :---: |
| <img src="wiring-top-view.jpg" alt="Top-Down Wiring" width="400"/> | <img src="oled-closeup.jpg" alt="OLED Close-up" width="400"/> |

---

## 📚 Required Arduino Libraries
Install these via the Arduino IDE Library Manager:
1. `Adafruit SSD1306`
2. `Adafruit GFX Library`
3. `DHT sensor library` by Adafruit

---

## 🚀 Future Upgrades
- Pomodoro completed session counter (`S:01`)
- Buzzer alert on session completion
- Custom 3D-printed desk enclosure

---

## 👨‍💻 Author
**Amit Vishwakarma**  
GitHub: [@amitvishwakarma-ec](https://github.com/amitvishwakarma-ec)
