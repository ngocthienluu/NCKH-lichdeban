# NCKH - Research & Development Projects

A collection of research and development projects combining IoT, embedded systems, and cross-platform applications.

## 📁 Projects Overview

### 1. **lich-de-ban** - Smart Weather Station & Calendar Device
A comprehensive embedded system project featuring real-time weather monitoring and event calendar display.

**Stack:**
- **Hardware:** ESP32 Microcontroller
- **Display:** TFT LCD 480x320 with LVGL Graphics Library
- **Sensors:** DHT22 (Temperature/Humidity), DS3231 RTC (Real-time Clock)
- **Connectivity:** WiFi, Firebase Cloud Database
- **External APIs:** OpenWeatherMap REST API
- **Storage:** EEPROM for persistent settings

**Key Features:**
- 🌡️ Real-time temperature and humidity monitoring
- ⛅ Live weather updates with dynamic icons
- 📅 Interactive calendar display for events
- 🕐 Accurate RTC-based timekeeping
- 🔥 Cloud sync via Firebase
- 📡 WiFi-enabled IoT connectivity

👉 [Full lich-de-ban README](./lich-de-ban/README.md)

---

### 2. **UI/todolist** - Cross-Platform Task Management App
A feature-rich Flutter application for managing daily tasks with cloud synchronization.

**Stack:**
- **Framework:** Flutter 3.0+
- **Language:** Dart
- **Backend:** Firebase Realtime Database
- **Target Platforms:** Android, iOS, Web, Linux, macOS, Windows

**Key Features:**
- ✅ Task management (CRUD)
- ☁️ Real-time Firebase sync
- 🔄 Offline support
- 📱 Multi-platform responsive UI
- 🎨 Material Design
- 🔐 Secure cloud storage

👉 [Full todolist README](./UI/todolist/README.md)

---

## 🚀 Quick Start

### lich-de-ban (Arduino/ESP32)
1. Install Arduino IDE & ESP32 support
2. Install: LVGL, TFT_eSPI, RTClib, DHT, Firebase libraries
3. Configure WiFi & API keys
4. Upload sketch

### todolist (Flutter)
\\\ash
cd UI/todolist
flutter pub get
flutter run
\\\

---

## 📚 Documentation

- [lich-de-ban README](./lich-de-ban/README.md)
- [todolist README](./UI/todolist/README.md)

---

**Status:** Active Development 🚀
