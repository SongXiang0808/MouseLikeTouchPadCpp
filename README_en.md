# MouseLikeTouchPadCpp

A C++ implementation that brings mouse-like functionality to Windows precision touchpads, starting with three-finger drag gestures.

[简体中文](README.md) | English

## 🎯 Project Vision

This project aims to create a comprehensive mouse-like experience for Windows precision touchpads, implementing advanced gesture controls that make touchpad interaction as intuitive and powerful as using a traditional mouse.

### Current Features

- ✅ **Three-Finger Drag**: Smooth and reliable three-finger drag gesture implementation
- ✅ **Advanced Smoothing**: Sophisticated trajectory smoothing algorithms for natural cursor movement
- ✅ **Contact Quarantine System**: Prevents accidental triggers by requiring new contacts to stabilize for 40ms
- ✅ **Cumulative Distance Detection**: Uses accumulated movement distance for reliable gesture recognition
- ✅ **Real-time HID Processing**: Direct Windows Raw Input API integration for low-latency response

### Planned Features

- 🔄 **Left/Right Click Gestures**: Tap and click gesture recognition
- 🔄 **Scroll Gestures**: Two-finger scrolling with momentum
- 🔄 **Multi-finger Gestures**: Four and five-finger desktop navigation
- 🔄 **Customizable Settings**: User-configurable gesture sensitivity and behavior
- 🔄 **Profile Management**: Different gesture profiles for different applications

## 🚀 Getting Started

### Prerequisites

- Windows 10/11 with precision touchpad
- MinGW-w64 or Visual Studio 2019+
- CMake 3.16+ (optional, for CMake build)

### Building from Source

#### Method 1: Using MinGW directly

```bash
# Clone the repository
git clone <your-repo-url>
cd MouseLikeTouchPadCpp

# Create build directory
mkdir build

# Compile
g++ -std=c++17 -Iinclude -O2 -DWIN32_LEAN_AND_MEAN -DUNICODE -D_UNICODE src/*.cpp -o build/MouseLikeTouchPadCpp.exe -luser32 -lshell32 -lcomctl32 -ladvapi32 -lhid -lsetupapi -static-libgcc -static-libstdc++
```

#### Method 2: Using CMake

```bash
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

### Installation

1. Run the compiled executable `MouseLikeTouchPadCpp.exe`
2. The application will run in the system tray
3. Right-click the tray icon to access settings and controls

## 🛠️ Technical Architecture

### Core Components

#### HID Processing Layer (`touchpad_helper.cpp`)
- **Raw Input Processing**: Direct integration with Windows Raw Input API
- **HID Report Parsing**: Complete HID report analysis for precision touchpad data
- **Contact Tracking**: Real-time finger contact detection and tracking

#### Gesture Recognition (`three_finger_drag.cpp`)
- **Cumulative Distance Algorithm**: Implements the same algorithm as the original C# project
- **State Management**: Robust state tracking for gesture initiation and termination
- **Timer-based Cleanup**: Automatic gesture cleanup with configurable timeouts

#### Distance Management (`distance_manager.cpp`)
- **Contact Quarantine System**: 40ms stabilization period for new contacts
- **Trusted Contact Tracking**: Only stable contacts participate in distance calculations
- **Advanced Smoothing**: Multi-layer smoothing algorithms for natural cursor movement

#### Finger Counting (`finger_counter.cpp`)
- **Threshold-based Detection**: Separate thresholds for gesture start (30px) and stop (15px)
- **Moving Average Tracking**: Accumulates movement distance over time
- **State Persistence**: Maintains gesture state across contact changes

### Algorithm Details

The project implements the exact same algorithms as the original [ThreeFingerDragOnWindows](https://github.com/ClementGre/ThreeFingerDragOnWindows) C# project:

1. **Contact Quarantine**: New finger contacts must remain stable for 40ms before participating in gesture detection
2. **Cumulative Distance**: Movement is accumulated over time rather than using instantaneous distance measurements
3. **Dual Thresholds**: Different thresholds for starting (30px accumulated) and stopping (15px accumulated) gestures
4. **ID-based Tracking**: Strict finger ID matching ensures gesture continuity

## 📁 Project Structure

```
MouseLikeTouchPadCpp/
├── include/           # Header files
│   ├── common.h       # Common data structures
│   ├── touchpad_helper.h
│   ├── three_finger_drag.h
│   ├── distance_manager.h
│   ├── finger_counter.h
│   ├── mouse_operations.h
│   ├── config_manager.h
│   ├── system_tray.h
│   ├── logger.h
│   └── hid_api.h      # HID API declarations
├── src/               # Source files
│   ├── main.cpp       # Application entry point
│   ├── touchpad_helper.cpp
│   ├── three_finger_drag.cpp
│   ├── distance_manager.cpp
│   ├── finger_counter.cpp
│   ├── mouse_operations.cpp
│   ├── config_manager.cpp
│   ├── system_tray.cpp
│   └── logger.cpp
├── config/            # Configuration files
│   └── app_config.ini # Application settings
├── build/             # Build output (ignored by git)
├── CMakeLists.txt     # CMake build configuration
├── README.md          # This file
└── LICENSE            # Project license
```

## ⚙️ Configuration

The application uses an INI configuration file located at `config/app_config.ini`:

```ini
[ThreeFingerDrag]
Enabled=true
CursorMove=true
CursorSpeed=2.0
CursorAcceleration=1.0
CursorAveraging=2
MaxFingerMoveDistance=100.0
ReleaseDelay=200
AllowReleaseAndRestart=true
```

### Configuration Options

- **Enabled**: Enable/disable three-finger drag functionality
- **CursorMove**: Allow cursor movement during drag
- **CursorSpeed**: Movement speed multiplier (default: 2.0)
- **CursorAcceleration**: Acceleration curve intensity (default: 1.0)
- **CursorAveraging**: Number of samples to average for smoothing (default: 2)
- **MaxFingerMoveDistance**: Maximum allowed finger movement distance
- **ReleaseDelay**: Delay before releasing drag when fingers stop moving (ms)
- **AllowReleaseAndRestart**: Allow restarting drag after brief pause

## 🔍 Troubleshooting

### Common Issues

1. **Gesture not detected**
   - Ensure your device has a precision touchpad
   - Check that the application is running with sufficient privileges
   - Verify touchpad drivers are up to date

2. **Jerky or unsmooth movement**
   - Adjust `CursorAveraging` setting (higher values = smoother)
   - Modify `CursorSpeed` for different responsiveness
   - Check system performance and close resource-intensive applications

3. **Compilation errors**
   - Ensure all required libraries are linked: `user32`, `shell32`, `hid`, `setupapi`
   - Verify MinGW version supports C++17
   - Check that Windows SDK is properly installed

### Debug Logging

The application outputs detailed logs to help diagnose issues:

```
TFD: ID: 0 x,y: 500,400, ID: 1 x,y: 600,500, ID: 2 x,y: 700,600 | 15
    fingers: 3, original: 3, moving: 3/3, dist: 25.5
    START DRAG, click down
```

## 🤝 Contributing

Contributions are welcome! Areas for improvement:

- Additional gesture implementations
- Performance optimizations
- Cross-platform support
- UI/UX improvements
- Test coverage

### Development Guidelines

1. Follow the existing code style and structure
2. Add appropriate comments for complex algorithms
3. Include relevant tests for new features
4. Update documentation for API changes

## 📚 References

This project is inspired by and implements algorithms from:

- [ThreeFingerDragOnWindows](https://github.com/ClementGre/ThreeFingerDragOnWindows) - Original C# implementation
- [Windows Raw Input API Documentation](https://docs.microsoft.com/en-us/windows/win32/inputdev/raw-input)
- [HID Usage Tables](https://usb.org/sites/default/files/hut1_22.pdf) - USB HID specification

## 📄 License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

## 🙏 Acknowledgments

- ClementGre for the original C# implementation and algorithm design
- Windows HID API documentation and community examples
- MinGW-w64 project for the compilation toolchain

---

**Note**: This project is currently in active development. Three-finger drag is fully implemented and stable. Additional mouse-like functionality is planned for future releases.