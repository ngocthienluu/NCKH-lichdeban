# NCKH - Các Dự Án Khoa Học & Kỹ Thuật

Repository này chứa một tập hợp các dự án liên quan đến IoT, nhúng (embedded systems) và phát triển ứng dụng với Android/iOS/Web.

## 🏗️ Cấu Trúc Dự Án

### 1. **lich-de-ban** - Trạm Thời Tiết Thông Minh với Lịch
Một thiết bị nhúng kế hợp giữa trạm thời tiết và lịch sự kiện được hiển thị trên màn hình TFT.

**Công nghệ sử dụng:**
- **Phần cứng**: ESP32/Arduino
- **Cảm biến**: DHT (nhiệt độ, độ ẩm), RTC (đồng hồ thật)
- **Hiển thị**: TFT LCD 480x320 với LVGL (Light and Versatile Graphics Library)
- **Kết nối**: WiFi, Firebase, API thời tiết OpenWeatherMap
- **Khác**: EEPROM để lưu trữ cài đặt

**Các file chính:**
- `dht_update_rtc.ino` - Mã Arduino chính, xử lý cảm biến, WiFi, hiển thị
- `ui/*.c` - Các thành phần giao diện người dùng (LVGL)
  - Lịch sự kiện
  - Thông tin thời tiết với biểu tượng
  - Nhiệt độ, độ ẩm, vị trí
  - Giao diện chỉnh sửa

**Tính năng:**
- 📊 Hiển thị dữ liệu thời tiết thực tế
- 📅 Hiển thị lịch sự kiện
- 🌡️ Theo dõi nhiệt độ và độ ẩm
- 🕐 Đồng hồ RTC chính xác
- ☁️ Cập nhật định kỳ từ API thời tiết
- 🔥 Tích hợp Firebase để lưu trữ dữ liệu

---

### 2. **UI/todolist** - Ứng Dụng Danh Sách Công Việc
Ứng dụng Flutter cho phép quản lý các công việc cần làm, hỗ trợ đa nền tảng.

**Công nghệ sử dụng:**
- **Framework**: Flutter (Dart)
- **Nền tảng hỗ trợ**: Android, iOS, Web, Linux, macOS, Windows
- **Backend**: Firebase Realtime Database
- **Quản lý trạng thái**: Dart/Flutter

**Các file chính:**
- `lib/` - Mã Dart chính
- `pubspec.yaml` - Quản lý dependencies

**Tính năng:**
- ✅ Tạo, xóa, cập nhật công việc
- 🔔 Đồng bộ dữ liệu qua Firebase
- 📱 Giao diện đáp ứng trên mọi nền tảng
- 💾 Lưu trữ dữ liệu đám mây

---

## 📋 Yêu Cầu & Cài Đặt

### Cho dự án lich-de-ban (Arduino/ESP32):
1. **Arduino IDE** hoặc **PlatformIO**
2. **Board ESP32** được chuẩn bị
3. **Libraries cần thiết:**
   - LVGL
   - TFT_eSPI
   - WiFi
   - RTClib
   - DHT
   - Firebase_ESP_Client
   - Arduino_JSON

4. **Cài đặt WiFi**: Sửa `ssid`, `password`, `APIKEY` (OpenWeatherMap), `CityID` trong code
5. **Firebase**: Cấu hình Firebase Realtime Database

### Cho dự án todolist (Flutter):
1. **Flutter SDK** (phiên bản 3.0 trở lên)
2. **Dart**
3. **IDE**: VSCode, Android Studio, hoặc Xcode (tuỳ nền tảng)

**Cài đặt:**
```bash
cd UI/todolist
flutter pub get
flutter run
```

---

## 🚀 Sử Dụng

### lich-de-ban:
1. Tải mã lên board ESP32 sử dụng Arduino IDE
2. Thiết bị sẽ hiển thị thời tiết, lịch, và dữ liệu cảm biến
3. Dữ liệu được đồng bộ với Firebase

### todolist:
1. Chạy ứng dụng Flutter trên nền tảng mong muốn
2. Tạo, sửa, xóa công việc cần làm
3. Dữ liệu tự động lưu trên Firebase

---

## 📂 Cấu Trúc Thư Mục

```
NCKH/
├── lich-de-ban/
│   ├── dht_update_rtc/
│   │   ├── dht_update_rtc.ino      # Mã Arduino chính
│   │   ├── ui.c, ui.h             # Giao diện LVGL chính
│   │   ├── ui_comp_*.c            # Các thành phần UI (lịch, hình ảnh, v.v.)
│   │   ├── ui_events.h            # Sự kiện giao diện
│   │   ├── ui_helpers.c           # Hàm hỗ trợ
│   │   └── ui_img_*.c             # Hình ảnh biệt dịch (biểu tượng thời tiết)
│   └── README.md
├── UI/
│   └── todolist/                   # Ứng dụng Flutter
│       ├── lib/                    # Mã nguồn Dart
│       ├── pubspec.yaml            # Cấu hình Flutter
│       └── *android, ios, web, ...*
└── readme.md                       # File này
```

---

## 🛠️ Công Nghệ Chính

| Dự Án | Công Nghệ |
|-------|----------|
| lich-de-ban | Arduino, ESP32, LVGL, Firebase |
| todolist | Flutter, Dart, Firebase |

---

## 📝 Ghi Chú

- Các dự án sử dụng Firebase để lưu trữ và đồng bộ dữ liệu
- API thời tiết sử dụng OpenWeatherMap API
- Giao diện LVGL cho lich-de-ban được tối ưu cho màn hình 480x320

---

## 👨‍💻 Tác Giả

Ngọc Thiên Lưu (ngocthienluu)

---

## 📄 License

MIT License

---

## 📚 Tài Liệu Tham Khảo

- [LVGL Documentation](https://docs.lvgl.io/)
- [Flutter Documentation](https://flutter.dev/docs)
- [Arduino Documentation](https://www.arduino.cc/reference/)
- [Firebase Documentation](https://firebase.google.com/docs)
- [OpenWeatherMap API](https://openweathermap.org/api)

---

**Cập nhật lần cuối:** 2026-03-24
