/**
 * @file touchpad_helper.cpp
 * @brief 触摸板数据处理实现，负责HID原始数据解析和触摸点提取
 * @author MouseLikeTouchPad Project
 *
 * 本文件实现了精密触摸板（Precision Touchpad）的核心功能：
 * - 检测系统中的精密触摸板设备
 * - 注册并接收HID原始输入数据
 * - 解析HID报告描述符和数据包
 * - 提取触摸点信息（ID、坐标等）
 * - 通过回调函数将解析后的触摸点数据传递给上层
 *
 * HID数据解析说明：
 * - 精密触摸板使用HID Usage Page 0x0D（Digitizer）Usage 0x05（Touch Pad）
 * - 数据以HID报告格式传输，包含多个触摸点的信息
 * - 每个触摸点包含：Contact ID (0x51)、X坐标 (0x30)、Y坐标 (0x31)
 * - 全局信息包含：Scan Time (0x56)、Contact Count (0x54)
 */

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

/**
 * @brief 触摸点创建辅助类
 *
 * 用于从HID原始数据中逐步构建完整的触摸点信息
 * 因为HID数据是分散的，需要收集contactId、x、y三个属性后才能创建完整的触摸点
 */
class TouchpadContactCreator {
public:
    int contactId = -1;  ///< 触摸点ID，-1表示未设置
    int x = -1;          ///< X坐标，-1表示未设置
    int y = -1;          ///< Y坐标，-1表示未设置

    /**
     * @brief 尝试创建完整的触摸点对象
     * @param contact 输出参数，创建成功时保存触摸点信息
     * @return bool 如果所有必需信息都已收集，则返回true并创建触摸点
     *
     * 只有当contactId、x、y三个属性都有效时，才能创建完整的触摸点
     */
    bool TryCreate(TouchpadContact& contact) {
        if (contactId >= 0 && x >= 0 && y >= 0) {
            contact.id = contactId;
            contact.x = static_cast<float>(x);
            contact.y = static_cast<float>(y);
            contact.inRange = true;   // 触摸点在检测范围内
            contact.isDown = true;    // 触摸点处于按下状态
            return true;
        }
        return false;
    }

    /**
     * @brief 清空所有属性，准备接收新的触摸点数据
     */
    void Clear() {
        contactId = -1;
        x = -1;
        y = -1;
    }
};

/**
 * @brief 将触摸点信息转换为可读字符串
 * @return std::string 格式化后的触摸点信息字符串
 *
 * 用于日志输出和调试，格式：ID: [id] x,y: [x],[y]
 */
std::string TouchpadContact::ToString() const {
    return "ID: " + std::to_string(id) + " x,y: " + std::to_string((int)x) + "," + std::to_string((int)y);
}

/**
 * @brief 获取TouchpadHelper单例实例
 * @return TouchpadHelper& 单例引用
 */
TouchpadHelper& TouchpadHelper::GetInstance() {
    static TouchpadHelper instance;
    return instance;
}

/**
 * @brief 检测系统中是否存在精密触摸板设备
 * @return bool 存在精密触摸板返回true，否则返回false
 *
 * 检测流程：
 * 1. 获取所有原始输入设备列表
 * 2. 遍历所有HID类型设备
 * 3. 检查设备的Usage Page和Usage是否匹配精密触摸板
 *    - Usage Page: 0x0D (Digitizer/数字化仪)
 *    - Usage: 0x05 (Touch Pad/触摸板)
 */
bool TouchpadHelper::TouchpadExists() {
    UINT deviceListCount = 0;
    UINT rawInputDeviceListSize = sizeof(RAWINPUTDEVICELIST);

    // 第一次调用获取设备数量
    if (GetRawInputDeviceList(nullptr, &deviceListCount, rawInputDeviceListSize) != 0) {
        return false;
    }

    // 分配缓冲区并获取设备列表
    std::vector<RAWINPUTDEVICELIST> devices(deviceListCount);
    if (GetRawInputDeviceList(devices.data(), &deviceListCount, rawInputDeviceListSize) == (UINT)-1) {
        return false;
    }

    // 遍历所有设备，查找精密触摸板
    for (const auto& device : devices) {
        if (device.dwType == RIM_TYPEHID) {  // 只处理HID设备
            UINT deviceInfoSize = 0;
            if (GetRawInputDeviceInfo(device.hDevice, RIDI_DEVICEINFO, nullptr, &deviceInfoSize) != 0) {
                continue;
            }

            RID_DEVICE_INFO deviceInfo = {};
            deviceInfo.cbSize = deviceInfoSize;
            if (GetRawInputDeviceInfo(device.hDevice, RIDI_DEVICEINFO, &deviceInfo, &deviceInfoSize) == (UINT)-1) {
                continue;
            }

            // 检查是否为精密触摸板 (usage page 0x0D, usage 0x05)
            if (deviceInfo.hid.usUsagePage == 0x0D && deviceInfo.hid.usUsage == 0x05) {
                Logger::GetInstance().Log("Found precision touchpad device");
                return true;
            }
        }
    }

    return false;
}

/**
 * @brief 初始化触摸板辅助器，注册接收原始输入数据
 * @param hwnd 接收原始输入消息的窗口句柄
 * @return bool 初始化成功返回true，失败返回false
 *
 * 注册精密触摸板设备以接收原始输入数据（WM_INPUT消息）
 * - Usage Page: 0x0D (Digitizer)
 * - Usage: 0x05 (Touch Pad)
 * - Flags: RIDEV_INPUTSINK | RIDEV_DEVNOTIFY
 *   - RIDEV_INPUTSINK: 即使窗口不在前台也能接收输入
 *   - RIDEV_DEVNOTIFY: 接收设备连接/断开通知
 */
bool TouchpadHelper::Initialize(HWND hwnd) {
    m_hwnd = hwnd;

    // 注册精密触摸板输入设备
    RAWINPUTDEVICE device = {};
    device.usUsagePage = 0x0D;    // Digitizer（数字化仪）
    device.usUsage = 0x05;        // Touch Pad（触摸板）
    device.dwFlags = RIDEV_INPUTSINK | RIDEV_DEVNOTIFY;
    device.hwndTarget = hwnd;

    if (!RegisterRawInputDevices(&device, 1, sizeof(RAWINPUTDEVICE))) {
        Logger::GetInstance().Log("Failed to register raw input device. Error: " + std::to_string(GetLastError()));
        return false;
    }

    Logger::GetInstance().Log("TouchpadHelper initialized successfully");
    return true;
}

/**
 * @brief 关闭触摸板辅助器，清理资源
 */
void TouchpadHelper::Shutdown() {
    m_callback = nullptr;
    m_hwnd = nullptr;
}

/**
 * @brief 设置触摸点数据回调函数
 * @param callback 回调函数，接收解析后的触摸点数据
 *
 * 当ProcessRawInput解析出触摸点数据后，会调用此回调函数
 */
void TouchpadHelper::SetCallback(ContactCallback callback) {
    m_callback = callback;
}

/**
 * @brief 处理原始输入数据，解析HID触摸板报告
 * @param wParam WM_INPUT消息的wParam参数
 * @param lParam WM_INPUT消息的lParam参数（HRAWINPUT句柄）
 * @return bool 处理成功返回true，失败返回false
 *
 * 这是整个触摸板数据处理的核心函数，执行以下步骤：
 * 1. 获取RAWINPUT数据结构
 * 2. 提取HID原始数据
 * 3. 获取HID预解析数据（Preparsed Data）
 * 4. 获取HID功能描述（Capabilities）
 * 5. 获取HID值功能描述（Value Caps）
 * 6. 遍历所有值功能，解析触摸点数据：
 *    - LinkCollection == 0: 全局数据（Scan Time、Contact Count）
 *    - LinkCollection > 0: 触摸点数据（Contact ID、X、Y坐标）
 * 7. 组装完整的触摸点列表
 * 8. 计算时间间隔
 * 9. 通过回调函数返回触摸点数据
 *
 * HID Usage说明：
 * - 0x0D/0x56: Scan Time - 扫描时间戳
 * - 0x0D/0x54: Contact Count - 触摸点数量
 * - 0x0D/0x51: Contact ID - 触摸点唯一标识
 * - 0x01/0x30: X坐标 (Generic Desktop X)
 * - 0x01/0x31: Y坐标 (Generic Desktop Y)
 */
bool TouchpadHelper::ProcessRawInput(WPARAM wParam, LPARAM lParam) {
    if (!m_callback) {
        return false;
    }

    // === 第1步：获取RAWINPUT数据大小 ===
    UINT rawInputSize = 0;
    UINT rawInputHeaderSize = sizeof(RAWINPUTHEADER);

    if (GetRawInputData((HRAWINPUT)lParam, RID_INPUT, nullptr, &rawInputSize, rawInputHeaderSize) != 0) {
        return false;
    }

    // === 第2步：获取RAWINPUT数据 ===
    std::vector<BYTE> rawInputBuffer(rawInputSize);
    RAWINPUT* rawInput = reinterpret_cast<RAWINPUT*>(rawInputBuffer.data());

    if (GetRawInputData((HRAWINPUT)lParam, RID_INPUT, rawInput, &rawInputSize, rawInputHeaderSize) != rawInputSize) {
        return false;
    }

    // === 第3步：提取HID原始数据 ===
    // HID数据由多个报告组成，每个报告大小为dwSizeHid字节
    std::vector<BYTE> rawHidData(rawInput->data.hid.dwSizeHid * rawInput->data.hid.dwCount);
    memcpy(rawHidData.data(), rawInput->data.hid.bRawData, rawHidData.size());

    // === 第4步：获取HID预解析数据（Preparsed Data） ===
    // 预解析数据包含HID报告描述符的解析结果，用于后续数据解析
    UINT preparsedDataSize = 0;
    if (GetRawInputDeviceInfo(rawInput->header.hDevice, RIDI_PREPARSEDDATA, nullptr, &preparsedDataSize) != 0) {
        return false;
    }

    std::vector<BYTE> preparsedDataBuffer(preparsedDataSize);
    PHIDP_PREPARSED_DATA preparsedData = reinterpret_cast<PHIDP_PREPARSED_DATA>(preparsedDataBuffer.data());

    if (GetRawInputDeviceInfo(rawInput->header.hDevice, RIDI_PREPARSEDDATA, preparsedData, &preparsedDataSize) != preparsedDataSize) {
        return false;
    }

    // === 第5步：获取HID功能描述（Capabilities） ===
    HIDP_CAPS caps = {};
    if (HidP_GetCaps(preparsedData, &caps) != HIDP_STATUS_SUCCESS) {
        return false;
    }

    // === 第6步：获取输入值功能描述（Value Caps） ===
    // Value Caps描述了所有可以从HID报告中读取的值（坐标、ID等）
    USHORT valueCapsLength = caps.NumberInputValueCaps;
    std::vector<HIDP_VALUE_CAPS> valueCaps(valueCapsLength);

    if (HidP_GetValueCaps(HidP_Input, valueCaps.data(), &valueCapsLength, preparsedData) != HIDP_STATUS_SUCCESS) {
        return false;
    }

    // === 第7步：解析触摸点数据 ===
    UINT scanTime = 0;                                      // 扫描时间戳
    UINT contactCount = 99;                                 // 触摸点数量（初始值99表示未设置）
    std::vector<TouchpadContactCreator> creators;           // 触摸点构建器列表
    std::vector<TouchpadContact> contacts;                  // 最终的触摸点列表

    std::string logMessage = "Parsing RawInput: ";

    // 按LinkCollection排序，确保按正确顺序处理数据
    // LinkCollection == 0 是全局数据，> 0 是各个触摸点的数据
    std::sort(valueCaps.begin(), valueCaps.end(), [](const HIDP_VALUE_CAPS& a, const HIDP_VALUE_CAPS& b) {
        return a.LinkCollection < b.LinkCollection;
    });

    // 遍历所有值功能描述符
    for (const auto& valueCap : valueCaps) {
        logMessage += "| ";

        // 遍历所有HID报告（通常一次WM_INPUT包含一个报告）
        for (DWORD contactIndex = 0; contactIndex < rawInput->data.hid.dwCount; contactIndex++) {
            logMessage += std::to_string(contactIndex) + ": ";

            // 定位到当前报告的数据
            BYTE* adjustedRawData = rawHidData.data() + (rawInput->data.hid.dwSizeHid * contactIndex);
            ULONG value = 0;

            // 获取当前值的Usage
            USHORT usage = valueCap.IsRange ? valueCap.Range.UsageMin : valueCap.NotRange.Usage;

            // 从HID报告中提取值
            if (HidP_GetUsageValue(HidP_Input, valueCap.UsagePage, valueCap.LinkCollection,
                usage, &value, preparsedData,
                (PCHAR)adjustedRawData, rawHidData.size()) != HIDP_STATUS_SUCCESS) {
                continue;
            }

            // === 根据LinkCollection和Usage类型处理数据 ===
            if (valueCap.LinkCollection == 0) {
                // --- 全局数据（LinkCollection == 0） ---
                if (valueCap.UsagePage == 0x0D && usage == 0x56) {
                    // Scan Time - 扫描时间戳
                    logMessage += "sT" + std::to_string(value) + " ";
                    scanTime = value;
                } else if (valueCap.UsagePage == 0x0D && usage == 0x54) {
                    // Contact Count - 当前触摸点总数
                    logMessage += "cC" + std::to_string(value) + " ";
                    contactCount = value;
                } else {
                    // 其他未知的全局Usage
                    logMessage += "0U" + std::to_string(valueCap.UsagePage) + "/" + std::to_string(usage) + " ";
                }
            } else {
                // --- 触摸点数据（LinkCollection > 0） ---
                // 确保creators数组有足够空间
                while (creators.size() <= contactIndex) {
                    creators.emplace_back();
                }

                if (valueCap.UsagePage == 0x0D && usage == 0x51) {
                    // Contact ID - 触摸点唯一标识符
                    logMessage += "ID" + std::to_string(value) + " ";
                    creators[contactIndex].contactId = static_cast<int>(value);
                } else if (valueCap.UsagePage == 0x01 && usage == 0x30) {
                    // X坐标 (Generic Desktop X)
                    logMessage += "X ";
                    creators[contactIndex].x = static_cast<int>(value);
                } else if (valueCap.UsagePage == 0x01 && usage == 0x31) {
                    // Y坐标 (Generic Desktop Y)
                    logMessage += "Y ";
                    creators[contactIndex].y = static_cast<int>(value);
                } else {
                    // 其他未知的触摸点Usage
                    logMessage += "U" + std::to_string(valueCap.UsagePage) + "/" + std::to_string(usage) + " ";
                }
            }
        }

        // 尝试从已收集的数据创建完整的触摸点
        for (auto& creator : creators) {
            TouchpadContact contact;
            // 如果Contact Count为0（无触摸）或已收集的触摸点数量未达到上限，则尝试创建
            if ((contactCount == 0 || contacts.size() < contactCount) && creator.TryCreate(contact)) {
                contacts.push_back(contact);
                creator.Clear();  // 清空已使用的creator
            }
        }

        // 如果已经收集到足够的触摸点，提前退出
        if (contactCount != 0 && contacts.size() >= contactCount) {
            break;
        }
    }

    Logger::GetInstance().Log(logMessage);

    // === 第8步：计算时间间隔 ===
    auto currentTime = std::chrono::high_resolution_clock::now();
    auto currentTimeMs = std::chrono::duration_cast<std::chrono::milliseconds>(currentTime.time_since_epoch()).count();
    long long elapsed = currentTimeMs - m_lastTime;
    m_lastTime = currentTimeMs;

    // === 第9步：通过回调函数返回触摸点数据 ===
    if (m_callback) {
        m_callback(contacts.data(), contacts.size(), elapsed);
    }

    return true;
}