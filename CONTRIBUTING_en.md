# Contributing to MouseLikeTouchPadCpp

Thank you for your interest in contributing to MouseLikeTouchPadCpp! This document provides guidelines and information for contributors.

[简体中文](CONTRIBUTING.md) | English

## 🎯 Project Goals

- Create a comprehensive mouse-like experience for Windows precision touchpads
- Maintain high performance and low latency
- Provide smooth and natural gesture recognition
- Support customizable user experiences

## 🛠️ Development Setup

### Prerequisites

- Windows 10/11 development environment
- MinGW-w64 or Visual Studio 2019+
- CMake 3.16+ (recommended)
- Git for version control

### Setting up the Development Environment

1. **Clone the repository**
   ```bash
   git clone <your-repo-url>
   cd MouseLikeTouchPadCpp
   ```

2. **Build the project**
   ```bash
   mkdir build && cd build
   cmake ..
   cmake --build . --config Release
   ```

3. **Run tests** (when available)
   ```bash
   ctest
   ```

## 📝 Coding Standards

### Code Style

- **Indentation**: 4 spaces (no tabs)
- **Naming conventions**:
  - Classes: `PascalCase` (e.g., `TouchpadHelper`)
  - Functions/Methods: `PascalCase` (e.g., `ProcessRawInput`)
  - Variables: `camelCase` (e.g., `contactId`)
  - Member variables: `m_camelCase` (e.g., `m_isDragging`)
  - Constants: `UPPER_SNAKE_CASE` (e.g., `RELEASE_FINGERS_THRESHOLD_MS`)

- **File organization**:
  - Header files in `include/`
  - Source files in `src/`
  - One class per file pair (`.h` and `.cpp`)

### Documentation

- Use clear, descriptive comments for complex algorithms
- Document public APIs with Doxygen-style comments
- Include inline comments for non-obvious code sections
- Update README.md for significant changes

### Example Code Style

```cpp
class TouchpadHelper {
public:
    // Brief description of what this function does
    bool ProcessRawInput(WPARAM wParam, LPARAM lParam);

private:
    bool m_isInitialized;
    static const int BUFFER_SIZE = 1024;
};

bool TouchpadHelper::ProcessRawInput(WPARAM wParam, LPARAM lParam) {
    // Get the size of raw input data
    UINT dataSize = 0;
    GetRawInputData(reinterpret_cast<HRAWINPUT>(lParam), RID_INPUT,
                   nullptr, &dataSize, sizeof(RAWINPUTHEADER));

    // Process the input...
    return true;
}
```

## 🔍 Areas for Contribution

### High Priority

1. **Additional Gestures**
   - Two-finger scrolling with momentum
   - Tap-to-click detection
   - Right-click gestures
   - Four/five-finger desktop navigation

2. **Performance Optimization**
   - Reduce CPU usage during idle
   - Optimize HID parsing algorithms
   - Memory usage improvements

3. **User Experience**
   - Configuration GUI
   - System tray improvements
   - Better error handling and user feedback

### Medium Priority

1. **Testing Framework**
   - Unit tests for core algorithms
   - Integration tests
   - Performance benchmarks

2. **Cross-platform Support**
   - Linux support investigation
   - macOS compatibility research

3. **Advanced Features**
   - Application-specific gesture profiles
   - Machine learning for gesture adaptation
   - Gesture recording and playback

## 🐛 Bug Reports

When reporting bugs, please include:

1. **Environment information**:
   - Windows version
   - Touchpad hardware/driver
   - Application version

2. **Steps to reproduce**:
   - Clear, numbered steps
   - Expected vs actual behavior
   - Screenshots/videos if applicable

3. **Debug information**:
   - Relevant log outputs
   - Configuration file contents
   - System specifications

## 💡 Feature Requests

For feature requests, please provide:

1. **Use case description**: What problem does this solve?
2. **Proposed solution**: How should it work?
3. **Alternatives considered**: What other approaches were considered?
4. **Implementation notes**: Any technical considerations

## 🔄 Pull Request Process

1. **Fork and create a branch**
   ```bash
   git checkout -b feature/your-feature-name
   ```

2. **Make your changes**
   - Follow coding standards
   - Add tests if applicable
   - Update documentation

3. **Test your changes**
   - Ensure all existing functionality works
   - Test edge cases
   - Verify performance impact

4. **Submit pull request**
   - Use descriptive title and description
   - Reference any related issues
   - Include screenshots for UI changes

### Pull Request Checklist

- [ ] Code follows project style guidelines
- [ ] Self-review completed
- [ ] Comments added for complex code
- [ ] Documentation updated
- [ ] Tests added/updated (when applicable)
- [ ] No new compiler warnings
- [ ] Functionality tested on target hardware

## 🧪 Testing Guidelines

### Manual Testing

- Test on different touchpad hardware when possible
- Verify gesture recognition accuracy
- Check performance under various load conditions
- Test configuration changes

### Automated Testing

- Write unit tests for pure functions
- Mock Windows APIs for testable components
- Use property-based testing for gesture algorithms

## 📚 Understanding the Codebase

### Key Components

1. **HID Processing** (`touchpad_helper.cpp`)
   - Raw Windows HID input processing
   - Contact parsing and validation

2. **Gesture Recognition** (`three_finger_drag.cpp`)
   - State machine for gesture detection
   - Timing and threshold management

3. **Distance Calculation** (`distance_manager.cpp`)
   - Contact quarantine system
   - Movement distance accumulation

4. **Mouse Operations** (`mouse_operations.cpp`)
   - Windows SendInput API integration
   - Cursor movement and clicking

### Algorithm Flow

```
Raw HID Input → Contact Parsing → Quarantine Check → Distance Calculation →
Gesture Recognition → State Management → Mouse Operations
```

## 📞 Getting Help

- **Questions**: Open a GitHub issue with the "question" label
- **Discussions**: Use GitHub Discussions for general topics
- **Real-time help**: Check if there's a Discord/chat community

## 🎉 Recognition

Contributors will be:
- Listed in README.md acknowledgments
- Tagged in release notes for their contributions
- Invited to provide input on project direction

Thank you for contributing to MouseLikeTouchPadCpp! 🚀