#include "touchpad_helper.h"
#include "logger.h"
#include "hid_api.h"
#include <vector>
#include <chrono>
#include <windows.h>
#include <winuser.h>
#include <algorithm>

#pragma comment(lib, "hid.lib")
#pragma comment(lib, "user32.lib")

// Contact creator helper class
class TouchpadContactCreator {
public:
    int contactId = -1;
    int x = -1;
    int y = -1;

    bool TryCreate(TouchpadContact& contact) {
        if (contactId >= 0 && x >= 0 && y >= 0) {
            contact.id = contactId;
            contact.x = static_cast<float>(x);
            contact.y = static_cast<float>(y);
            contact.inRange = true;
            contact.isDown = true;
            return true;
        }
        return false;
    }

    void Clear() {
        contactId = -1;
        x = -1;
        y = -1;
    }
};

std::string TouchpadContact::ToString() const {
    return "ID: " + std::to_string(id) + " x,y: " + std::to_string((int)x) + "," + std::to_string((int)y);
}

TouchpadHelper& TouchpadHelper::GetInstance() {
    static TouchpadHelper instance;
    return instance;
}

bool TouchpadHelper::TouchpadExists() {
    UINT deviceListCount = 0;
    UINT rawInputDeviceListSize = sizeof(RAWINPUTDEVICELIST);

    if (GetRawInputDeviceList(nullptr, &deviceListCount, rawInputDeviceListSize) != 0) {
        return false;
    }

    std::vector<RAWINPUTDEVICELIST> devices(deviceListCount);
    if (GetRawInputDeviceList(devices.data(), &deviceListCount, rawInputDeviceListSize) == (UINT)-1) {
        return false;
    }

    for (const auto& device : devices) {
        if (device.dwType == RIM_TYPEHID) {
            UINT deviceInfoSize = 0;
            if (GetRawInputDeviceInfo(device.hDevice, RIDI_DEVICEINFO, nullptr, &deviceInfoSize) != 0) {
                continue;
            }

            RID_DEVICE_INFO deviceInfo = {};
            deviceInfo.cbSize = deviceInfoSize;
            if (GetRawInputDeviceInfo(device.hDevice, RIDI_DEVICEINFO, &deviceInfo, &deviceInfoSize) == (UINT)-1) {
                continue;
            }

            // Check for precision touchpad (usage page 0x0D, usage 0x05)
            if (deviceInfo.hid.usUsagePage == 0x0D && deviceInfo.hid.usUsage == 0x05) {
                Logger::GetInstance().Log("Found precision touchpad device");
                return true;
            }
        }
    }

    return false;
}

bool TouchpadHelper::Initialize(HWND hwnd) {
    m_hwnd = hwnd;

    // Register for precision touchpad input
    RAWINPUTDEVICE device = {};
    device.usUsagePage = 0x0D;    // Digitizer
    device.usUsage = 0x05;        // Touch Pad
    device.dwFlags = RIDEV_INPUTSINK | RIDEV_DEVNOTIFY;
    device.hwndTarget = hwnd;

    if (!RegisterRawInputDevices(&device, 1, sizeof(RAWINPUTDEVICE))) {
        Logger::GetInstance().Log("Failed to register raw input device. Error: " + std::to_string(GetLastError()));
        return false;
    }

    Logger::GetInstance().Log("TouchpadHelper initialized successfully");
    return true;
}

void TouchpadHelper::Shutdown() {
    m_callback = nullptr;
    m_hwnd = nullptr;
}

void TouchpadHelper::SetCallback(ContactCallback callback) {
    m_callback = callback;
}

bool TouchpadHelper::ProcessRawInput(WPARAM wParam, LPARAM lParam) {
    if (!m_callback) {
        return false;
    }

    // Get RAWINPUT size
    UINT rawInputSize = 0;
    UINT rawInputHeaderSize = sizeof(RAWINPUTHEADER);

    if (GetRawInputData((HRAWINPUT)lParam, RID_INPUT, nullptr, &rawInputSize, rawInputHeaderSize) != 0) {
        return false;
    }

    // Get RAWINPUT data
    std::vector<BYTE> rawInputBuffer(rawInputSize);
    RAWINPUT* rawInput = reinterpret_cast<RAWINPUT*>(rawInputBuffer.data());

    if (GetRawInputData((HRAWINPUT)lParam, RID_INPUT, rawInput, &rawInputSize, rawInputHeaderSize) != rawInputSize) {
        return false;
    }

    // Extract HID raw data
    std::vector<BYTE> rawHidData(rawInput->data.hid.dwSizeHid * rawInput->data.hid.dwCount);
    memcpy(rawHidData.data(), rawInput->data.hid.bRawData, rawHidData.size());

    // Get preparsed data
    UINT preparsedDataSize = 0;
    if (GetRawInputDeviceInfo(rawInput->header.hDevice, RIDI_PREPARSEDDATA, nullptr, &preparsedDataSize) != 0) {
        return false;
    }

    std::vector<BYTE> preparsedDataBuffer(preparsedDataSize);
    PHIDP_PREPARSED_DATA preparsedData = reinterpret_cast<PHIDP_PREPARSED_DATA>(preparsedDataBuffer.data());

    if (GetRawInputDeviceInfo(rawInput->header.hDevice, RIDI_PREPARSEDDATA, preparsedData, &preparsedDataSize) != preparsedDataSize) {
        return false;
    }

    // Get HID capabilities
    HIDP_CAPS caps = {};
    if (HidP_GetCaps(preparsedData, &caps) != HIDP_STATUS_SUCCESS) {
        return false;
    }

    // Get value capabilities
    USHORT valueCapsLength = caps.NumberInputValueCaps;
    std::vector<HIDP_VALUE_CAPS> valueCaps(valueCapsLength);

    if (HidP_GetValueCaps(HidP_Input, valueCaps.data(), &valueCapsLength, preparsedData) != HIDP_STATUS_SUCCESS) {
        return false;
    }

    // Parse touch data
    UINT scanTime = 0;
    UINT contactCount = 99;
    std::vector<TouchpadContactCreator> creators;
    std::vector<TouchpadContact> contacts;

    std::string logMessage = "Parsing RawInput: ";

    // Sort by LinkCollection to process in correct order
    std::sort(valueCaps.begin(), valueCaps.end(), [](const HIDP_VALUE_CAPS& a, const HIDP_VALUE_CAPS& b) {
        return a.LinkCollection < b.LinkCollection;
    });

    for (const auto& valueCap : valueCaps) {
        logMessage += "| ";

        for (DWORD contactIndex = 0; contactIndex < rawInput->data.hid.dwCount; contactIndex++) {
            logMessage += std::to_string(contactIndex) + ": ";

            BYTE* adjustedRawData = rawHidData.data() + (rawInput->data.hid.dwSizeHid * contactIndex);
            ULONG value = 0;

            USHORT usage = valueCap.IsRange ? valueCap.Range.UsageMin : valueCap.NotRange.Usage;

            if (HidP_GetUsageValue(HidP_Input, valueCap.UsagePage, valueCap.LinkCollection,
                usage, &value, preparsedData,
                (PCHAR)adjustedRawData, rawHidData.size()) != HIDP_STATUS_SUCCESS) {
                continue;
            }

            // Process based on LinkCollection and Usage
            if (valueCap.LinkCollection == 0) {
                // Global values
                if (valueCap.UsagePage == 0x0D && usage == 0x56) {
                    // Scan Time
                    logMessage += "sT" + std::to_string(value) + " ";
                    scanTime = value;
                } else if (valueCap.UsagePage == 0x0D && usage == 0x54) {
                    // Contact Count
                    logMessage += "cC" + std::to_string(value) + " ";
                    contactCount = value;
                } else {
                    logMessage += "0U" + std::to_string(valueCap.UsagePage) + "/" + std::to_string(usage) + " ";
                }
            } else {
                // Contact-specific values
                while (creators.size() <= contactIndex) {
                    creators.emplace_back();
                }

                if (valueCap.UsagePage == 0x0D && usage == 0x51) {
                    // Contact ID
                    logMessage += "ID" + std::to_string(value) + " ";
                    creators[contactIndex].contactId = static_cast<int>(value);
                } else if (valueCap.UsagePage == 0x01 && usage == 0x30) {
                    // X coordinate
                    logMessage += "X ";
                    creators[contactIndex].x = static_cast<int>(value);
                } else if (valueCap.UsagePage == 0x01 && usage == 0x31) {
                    // Y coordinate
                    logMessage += "Y ";
                    creators[contactIndex].y = static_cast<int>(value);
                } else {
                    logMessage += "U" + std::to_string(valueCap.UsagePage) + "/" + std::to_string(usage) + " ";
                }
            }
        }

        // Try to create contacts from current data
        for (auto& creator : creators) {
            TouchpadContact contact;
            if ((contactCount == 0 || contacts.size() < contactCount) && creator.TryCreate(contact)) {
                contacts.push_back(contact);
                creator.Clear();
            }
        }

        if (contactCount != 0 && contacts.size() >= contactCount) {
            break;
        }
    }

    Logger::GetInstance().Log(logMessage);

    // Calculate elapsed time
    auto currentTime = std::chrono::high_resolution_clock::now();
    auto currentTimeMs = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime.time_since_epoch()).count();
    long long elapsed = currentTimeMs - m_lastTime;
    m_lastTime = currentTimeMs;

    // Call the callback with the parsed contacts
    if (m_callback) {
        m_callback(contacts.data(), contacts.size(), elapsed);
    }

    return true;
}