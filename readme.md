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

**Folder Structure:**
```
lich-de-ban/
├── dht_update_rtc.ino        # Main Arduino firmware
├── ui.c/ui.h                 # Core LVGL UI framework
├── ui_Screen*.c              # Screen layouts (1-3)
├── ui_comp_*.c               # Reusable UI components (calendar, images)
├── ui_events.h               # Event handlers
├── ui_helpers.c              # Utility functions
└── ui_img_*.c                # Embedded weather icon assets
```

---

### 2. **UI/todolist** - Cross-Platform Task Management App
A feature-rich Flutter application for managing daily tasks with cloud synchronization.

**Stack:**
- **Framework:** Flutter 3.0+
- **Language:** Dart
- **Backend:** Firebase Realtime Database
- **Target Platforms:** Android, iOS, Web, Linux, macOS, Windows

**Key Features:**
- ✅ Create, read, update, and delete tasks
- ☁️ Real-time Firebase synchronization
- 🔄 Offline-first architecture
- 📱 Responsive UI across all platforms
- 🎯 Clean Material Design interface
- 🔐 Secure cloud storage

**Platform Support:**
| Platform | Status |
|----------|--------|
| Android  | ✅ Fully Supported |
| iOS      | ✅ Fully Supported |
| Web      | ✅ Fully Supported |
| Windows  | ✅ Fully Supported |
| Linux    | ✅ Fully Supported |
| macOS    | ✅ Fully Supported |

---

## 🚀 Getting Started

### Prerequisites
- Git
- Basic command-line knowledge
- GitHub account (for cloning)

### lich-de-ban Setup

**Requirements:**
- Arduino IDE 1.8.19+ or PlatformIO
- ESP32 Board Support Package
- USB-to-Serial Driver

**Dependencies:**
```
LVGL (v8.0+)
TFT_eSPI
WiFi
HTTPClient
RTClib
DHT
Firebase ESP Client
Arduino_JSON
EEPROM
```

**Installation:**
1. Clone the repository
2. Open `dht_update_rtc.ino` in Arduino IDE
3. Install required libraries via Library Manager
4. Configure WiFi credentials and API keys
5. Select ESP32 board and COM port
6. Upload sketch to device

**Configuration:**
Edit these in `dht_update_rtc.ino`:
```cpp
const char *ssid = "YOUR_SSID";
const char *password = "YOUR_PASSWORD";
String APIKEY = "YOUR_OPENWEATHERMAP_API_KEY";
String CityID = "YOUR_CITY_ID";
```

### todolist Setup

**Requirements:**
- Flutter SDK (3.0 or higher)
- Dart SDK (included with Flutter)
- IDE: VSCode, Android Studio, or Xcode

**Installation:**
```bash
cd UI/todolist
flutter pub get
flutter run
```

**Platform-Specific Setup:**
- **Android:** Android Studio & Android SDK
- **iOS:** Xcode & iOS Deployment Target 11.0+
- **Web:** Chrome or Firefox
- **Desktop:** Native development tools

---

## 📚 Technology Stack

| Component | Technology |
|-----------|-----------|
| Firmware | Arduino C++ |
| UI Embedded | LVGL |
| Display Driver | TFT_eSPI |
| Mobile/Cross-platform | Flutter/Dart |
| Cloud Backend | Firebase |
| IoT Protocol | WiFi + REST APIs |

---

## 🔌 Hardware Connections

### lich-de-ban Pinout (ESP32)
```
DHT22 Data    → GPIO 4
RTC SDA       → GPIO 21
RTC SCL       → GPIO 22
TFT CS        → GPIO 5
TFT DC        → GPIO 2
TFT MOSI      → GPIO 23
TFT CLK       → GPIO 18
TFT RST       → GPIO 12
TFT BL        → GPIO 13
```

---

## 🔐 Security & Configuration

### Firebase Setup
1. Create Firebase Project at https://firebase.google.com
2. Enable Realtime Database
3. Configure security rules for public/private access
4. Copy Firebase credentials to code

### API Keys
- **OpenWeatherMap:** Register at https://openweathermap.org/api
- Obtain free API key (5-day forecast available)
- Store securely in EEPROM on device

---

## 📊 Architecture Diagrams

### lich-de-ban Data Flow
```
DHT22 → ESP32 → TFT Display
    ↓
OpenWeatherMap API → Firebase → Mobile App
    ↓
RTC (Local Time)
```

### todolist Synchronization
```
Local Storage ↔ Firebase → Cloud ↔ Other Devices
```

---

## 🐛 Troubleshooting

### lich-de-ban Issues

**WiFi Connection Fails:**
- Verify SSID and password
- Check WiFi signal strength
- Restart ESP32

**Weather Data Not Updating:**
- Verify API key validity
- Check API rate limits (free tier: 60 calls/min)
- Verify internet connectivity

**Display Issues:**
- Check TFT cable connections
- Verify TFT_eSPI pin configuration
- Update LVGL library

### todolist Issues

**Firebase Sync Not Working:**
- Verify internet connectivity
- Check Firebase credentials
- Review Firebase security rules
- Clear app cache

**Build Errors:**
```bash
# Clean and rebuild
flutter clean
flutter pub get
flutter run --verbose
```

---

## 📝 Project Documentation

- [lich-de-ban Details](./lich-de-ban/README.md)
- [todolist Details](./UI/todolist/README.md)
- [Firebase Documentation](https://firebase.google.com/docs)
- [LVGL API Reference](https://docs.lvgl.io/)
- [Flutter Documentation](https://flutter.dev/docs)

---

## 🤝 Contributing

Contributions are welcome! Please:
1. Fork the repository
2. Create feature branch (`git checkout -b feature/amazing-feature`)
3. Commit changes (`git commit -m 'Add amazing feature'`)
4. Push to branch (`git push origin feature/amazing-feature`)
5. Open Pull Request

---

## 📄 License

This project is licensed under the MIT License - see LICENSE file for details.

---

## 👨‍💻 Authors

- **Ngọc Thiên Lưu** (ngocthienluu)
- Contributors welcome!

---

## 📞 Support

For issues, questions, or suggestions:
- Open GitHub Issues
- Check existing documentation
- Review troubleshooting guides

---

**Last Updated:** March 24, 2026  
**Project Status:** Active Development 🚀
