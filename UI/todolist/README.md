# todolist - Cross-Platform Task Management Application

> A modern, multi-platform task management app built with Flutter, featuring real-time Firebase synchronization and beautiful UI.

![Flutter](https://img.shields.io/badge/Flutter-3.0+-blue?logo=flutter)
![Dart](https://img.shields.io/badge/Dart-3.0+-green?logo=dart)
![Firebase](https://img.shields.io/badge/Firebase-Latest-yellow?logo=firebase)
![License](https://img.shields.io/badge/License-MIT-red)

## 🎯 Overview

**todolist** is a production-ready task management application that demonstrates modern Flutter development practices including:
- Cross-platform development (6 platforms from 1 codebase)
- Cloud synchronization with Firebase
- State management and reactive programming
- Beautiful Material Design UI
- Offline-first architecture

## ✨ Features

### Core Functionality
- **✅ Task Management**
  - Create new tasks
  - Update existing tasks
  - Mark tasks as complete/incomplete
  - Delete tasks
  - Drag-and-drop reordering (future)

- **☁️ Cloud Synchronization**
  - Real-time Firebase sync
  - Offline support
  - Auto-sync when online
  - Conflict resolution

- **📱 Cross-Platform Support**
  - Android (native)
  - iOS (native)
  - Web (responsive)
  - Windows (desktop)
  - Linux (desktop)
  - macOS (desktop)

- **🎨 User Interface**
  - Material Design 3
  - Light/Dark mode support
  - Responsive layouts
  - Smooth animations
  - Intuitive navigation

- **🔐 Features**
  - Secure cloud storage
  - Data encryption
  - User authentication ready
  - Premium ready

## 🛠️ Technology Stack

### Development
```
Framework    : Flutter 3.0+
Language     : Dart 3.0+
IDE          : VSCode / Android Studio / Xcode
Build Tool   : Flutter CLI
```

### Backend
```
Database     : Firebase Realtime Database
Auth         : Firebase Authentication (ready)
Storage      : Cloud Firestore (optional)
Functions    : Cloud Functions (optional)
```

### Dependencies
```yaml
# Core
flutter: SDK
cupertino_icons: UI icons

# State Management
provider: ^6.0.0
riverpod: ^2.0.0 (alternative)

# Firebase
firebase_core: ^2.0.0
firebase_database: ^10.0.0
firebase_auth: ^4.0.0 (optional)

# UI/UX
google_fonts: ^4.0.0
animations: ^2.0.0
flutter_local_notifications: ^14.0.0

# Utilities
intl: ^0.18.0
path_provider: ^2.0.0
shared_preferences: ^2.0.0
```

## 📦 Installation & Setup

### Prerequisites
```bash
# Required tools
- Flutter SDK 3.0 or higher
- Dart SDK 3.0 or higher
- Git
- Android Studio (for Android development)
- Xcode (for iOS/macOS development)
- Chrome (for Web development)
```

### Installation Steps

**1. Clone Repository**
```bash
git clone https://github.com/your-username/todolist.git
cd UI/todolist
```

**2. Install Dependencies**
```bash
flutter pub get
```

**3. Get Flutter Packages**
```bash
flutter pub get
flutter pub upgrade
```

**4. Firebase Configuration**
- Create Firebase project at https://console.firebase.google.com
- Download `google-services.json` (Android) and `GoogleService-Info.plist` (iOS)
- Place in appropriate directories:
  ```
  android/app/google-services.json
  ios/Runner/GoogleService-Info.plist
  ```

**5. Generate Code (if needed)**
```bash
flutter pub run build_runner build
```

## 🚀 Running the App

### Development
```bash
# Run on all platforms
flutter run

# Run on specific device
flutter run -d chrome          # Web browser
flutter run -d windows         # Windows desktop
flutter run -d linux           # Linux desktop
flutter run -d macos           # macOS
flutter run -d emulator        # Android emulator
flutter run -d simulator       # iOS simulator
```

### Build for Production

**Android (APK)**
```bash
flutter build apk --release
# Output: build/app/outputs/flutter-apk/app-release.apk
```

**Android (App Bundle)**
```bash
flutter build appbundle --release
# For Play Store submission
```

**iOS**
```bash
flutter build ios --release
# Use Xcode for signing and distribution
open ios/Runner.xcworkspace
```

**Web**
```bash
flutter build web --release
# Output: build/web
# Deploy to any hosting service
```

**Windows**
```bash
flutter build windows --release
# Output: build/windows/runner/Release/todolist.exe
```

**Linux**
```bash
flutter build linux --release
# Output: build/linux/x64/release/bundle/todolist
```

## 📱 Platform Support Matrix

| Platform | Status | Requirements |
|----------|--------|--------------|
| **Android** | ✅ Full | API 21+ (Android 5.0+) |
| **iOS** | ✅ Full | iOS 11.0+ |
| **Web** | ✅ Full | Modern browsers (Chrome, Firefox, Safari) |
| **Windows** | ✅ Full | Windows 7+ |
| **Linux** | ✅ Full | GTK 3.22+ |
| **macOS** | ✅ Full | macOS 10.13+ |

## 📁 Project Structure

```
todolist/
├── lib/
│   ├── main.dart                 # App entry point
│   ├── screens/
│   │   ├── home_screen.dart
│   │   ├── task_detail_screen.dart
│   │   └── settings_screen.dart
│   ├── models/
│   │   ├── task.dart
│   │   └── user.dart
│   ├── services/
│   │   ├── firebase_service.dart
│   │   ├── task_service.dart
│   │   └── auth_service.dart
│   ├── widgets/
│   │   ├── task_card.dart
│   │   ├── task_input.dart
│   │   └── app_drawer.dart
│   ├── providers/
│   │   ├── task_provider.dart
│   │   └── auth_provider.dart
│   └── theme/
│       ├── app_theme.dart
│       └── colors.dart
│
├── assets/
│   ├── images/
│   ├── icons/
│   └── fonts/
│
├── test/
│   ├── widget_test.dart
│   ├── unit_tests/
│   └── integration_test/
│
├── android/
│   ├── app/
│   ├── gradle/
│   └── local.properties
│
├── ios/
│   ├── Runner/
│   ├── Runner.xcworkspace/
│   └── Podfile
│
├── web/
│   ├── index.html
│   ├── styles.css
│   └── main_page.js
│
├── windows/
│   ├── app/
│   ├── cmake/
│   └── runner/
│
├── linux/
│   ├── app/
│   ├── cmake/
│   └── runner/
│
├── macos/
│   ├── Runner/
│   ├── Runner.xcworkspace/
│   └── Podfile
│
├── pubspec.yaml                  # Dependencies
├── pubspec.lock                  # Dependency lock file
├── analysis_options.yaml         # Lint rules
├── README.md                     # This file
└── .gitignore
```

## 🔧 Configuration

### Firebase Configuration
```dart
// lib/services/firebase_service.dart
Future<void> initializeFirebase() async {
  await Firebase.initializeApp(
    options: DefaultFirebaseOptions.currentPlatform,
  );
}
```

### App Configuration
```dart
// lib/theme/app_theme.dart
class AppTheme {
  static const String appName = 'todolist';
  static const String appVersion = '1.0.0';
  
  // Color palette
  static const Color primaryColor = Color(0xFF2196F3);
  static const Color accentColor = Color(0xFFFF4081);
}
```

## 🧪 Testing

### Unit Tests
```bash
flutter test test/unit_tests/
```

### Widget Tests
```bash
flutter test test/widget_test.dart
```

### Integration Tests
```bash
flutter test integration_test/
```

### Code Coverage
```bash
flutter test --coverage
```

## 📊 Architecture Patterns

### State Management: Provider Pattern
```dart
// Using Provider for state management
class TaskProvider extends ChangeNotifier {
  List<Task> _tasks = [];
  
  void addTask(Task task) {
    _tasks.add(task);
    notifyListeners();
  }
}

// Usage
Consumer<TaskProvider>(
  builder: (context, taskProvider, child) {
    return ListView(
      children: taskProvider.tasks
          .map((task) => TaskCard(task: task))
          .toList(),
    );
  },
)
```

### Data Models
```dart
class Task {
  final String id;
  final String title;
  final String description;
  final bool isComplete;
  final DateTime createdAt;
  
  Task({
    required this.id,
    required this.title,
    this.description = '',
    this.isComplete = false,
    required this.createdAt,
  });
  
  // Firebase serialization
  Map<String, dynamic> toMap() => {
    'id': id,
    'title': title,
    'description': description,
    'isComplete': isComplete,
    'createdAt': createdAt.toIso8601String(),
  };
}
```

## 🔐 Security Best Practices

- ✅ Never hardcode API keys or secrets
- ✅ Use Firebase Security Rules for database access
- ✅ Enable HTTPS only for API calls
- ✅ Implement proper authentication
- ✅ Validate user input
- ✅ Use environment variables for sensitive data

## 📈 Performance Optimization

### Build Optimization
```bash
# Create release build
flutter build apk --split-per-abi --release

# Analyze bundle size
flutter build appbundle --analyze-size
```

### Runtime Optimization
- Use `const` constructors
- Implement efficient ListView/GridView
- Avoid unnecessary rebuilds with Provider
- Use `ChangeNotifierProxyProvider` carefully

## 🐛 Troubleshooting

### Common Issues

**Build Fails: SDK not found**
```bash
# Solution: Run flutter doctor
flutter doctor
flutter doctor --android-licenses
```

**Android Build Issues**
```bash
# Clean and rebuild
cd android
./gradlew clean
cd ..
flutter clean
flutter pub get
flutter run
```

**iOS Pod Issues**
```bash
# Update pods
cd ios
pod deintegrate
pod install
cd ..
flutter run
```

**Firebase Connection Issues**
```bash
# Verify Firebase configuration
firebase login
firebase init
```

## 📚 Documentation & Resources

### Official Docs
- [Flutter Documentation](https://flutter.dev/docs)
- [Firebase Documentation](https://firebase.google.com/docs)
- [Dart Language Tour](https://dart.dev/guides/language/language-tour)

### Learning Resources
- [Flutter Codelabs](https://flutter.dev/learn)
- [Firebase Tutorials](https://firebase.google.com/learn)
- [Provider Package Docs](https://pub.dev/packages/provider)

### Community
- [Flutter Community](https://flutter.dev/community)
- [Stack Overflow - Flutter Tag](https://stackoverflow.com/questions/tagged/flutter)

## 📊 Code Quality

### Lint Configuration
```bash
flutter analyze
```

### Code Formatting
```bash
# Format all Dart files
dart format lib/ test/
```

### Static Analysis
```bash
# Enable strict analysis
flutter analyze --fatal-infos
```

## 🚀 Deployment

### Play Store (Android)
1. Create keystore
2. Configure signing in `android/key.properties`
3. Build app bundle: `flutter build appbundle --release`
4. Upload to Play Console

### App Store (iOS)
1. Create App ID in Apple Developer
2. Configure signing in Xcode
3. Build: `flutter build ios --release`
4. Upload via Xcode or Transporter

### Web Hosting
```bash
flutter build web --release
# Deploy build/web to:
# - Firebase Hosting
# - Netlify
# - Vercel
# - GitHub Pages
```

## 📝 Changelog

### Version 1.0.0 (March 24, 2026)
- ✨ Initial release
- ✅ Task CRUD operations
- ☁️ Firebase integration
- 📱 Multi-platform support
- 🎨 Material Design UI

## 🤝 Contributing

Contributions welcome!

1. Fork the repository
2. Create feature branch: `git checkout -b feature/amazing-feature`
3. Commit changes: `git commit -m 'Add amazing feature'`
4. Push to branch: `git push origin feature/amazing-feature`
5. Open Pull Request

## 📄 License

MIT License © 2024 - See LICENSE file for details

## 👨‍💻 Author

**Ngọc Thiên Lưu**
- GitHub: [@ngocthienluu](https://github.com/ngocthienluu)

---

**Last Updated:** March 24, 2026  
**Status:** Active Development 🚀
