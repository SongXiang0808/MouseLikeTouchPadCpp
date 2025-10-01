/**
 * @file system_tray.cpp
 * @brief 系统托盘功能实现，提供系统托盘图标和右键菜单
 * @author Three Finger Drag C++ Team
 *
 * 主要功能：
 * 1. 创建和管理系统托盘图标
 * 2. 实现右键上下文菜单
 * 3. 处理用户交互（点击、菜单选择）
 * 4. 显示气球提示
 * 5. 快速切换功能启用/禁用
 */

#include "system_tray.h"
#include "logger.h"
#include "config_manager.h"
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <string>

/**
 * @brief 构造函数
 * 初始化系统托盘对象的所有成员变量
 */
SystemTray::SystemTray()
    : m_hwnd(nullptr)
    , m_contextMenu(nullptr)
    , m_isVisible(false) {
    ZeroMemory(&m_nid, sizeof(m_nid));
}

/**
 * @brief 析构函数
 * 清理系统托盘资源
 */
SystemTray::~SystemTray() {
    Shutdown();
}

/**
 * @brief 初始化系统托盘
 * @param hwnd 主窗口句柄，用于接收托盘消息
 * @return bool 初始化成功返回 true，失败返回 false
 *
 * 初始化步骤：
 * 1. 配置 NOTIFYICONDATA 结构
 * 2. 加载应用程序图标
 * 3. 设置工具提示文本
 * 4. 将图标添加到系统托盘
 * 5. 创建上下文菜单
 */
bool SystemTray::Initialize(HWND hwnd) {
    m_hwnd = hwnd;

    // 初始化 NOTIFYICONDATA 结构
    m_nid.cbSize = sizeof(NOTIFYICONDATA);
    m_nid.hWnd = hwnd;
    m_nid.uID = ID_TRAY_ICON;
    m_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    m_nid.uCallbackMessage = WM_TRAY_CALLBACK;

    // 加载默认图标（使用应用程序图标）
    m_nid.hIcon = LoadIcon(GetModuleHandle(nullptr), IDI_APPLICATION);

    // 设置工具提示
    wcscpy_s(m_nid.szTip, sizeof(m_nid.szTip) / sizeof(WCHAR), L"Three Finger Drag C++");

    // 将图标添加到系统托盘
    if (!Shell_NotifyIcon(NIM_ADD, &m_nid)) {
        Logger::GetInstance().Log("Failed to add system tray icon");
        return false;
    }

    CreateContextMenu();
    m_isVisible = true;

    Logger::GetInstance().Log("System tray initialized successfully");
    return true;
}

/**
 * @brief 关闭并清理系统托盘
 *
 * 清理步骤：
 * 1. 从系统托盘移除图标
 * 2. 销毁上下文菜单
 */
void SystemTray::Shutdown() {
    if (m_isVisible) {
        Shell_NotifyIcon(NIM_DELETE, &m_nid);
        m_isVisible = false;
    }

    if (m_contextMenu) {
        DestroyMenu(m_contextMenu);
        m_contextMenu = nullptr;
    }
}

/**
 * @brief 创建右键上下文菜单
 *
 * 菜单项：
 * 1. Enable/Disable - 切换功能启用状态
 * 2. Open Config File - 打开配置文件
 * 3. Exit - 退出应用程序
 */
void SystemTray::CreateContextMenu() {
    m_contextMenu = CreatePopupMenu();
    if (!m_contextMenu) return;

    AppendMenu(m_contextMenu, MF_STRING, ID_MENU_TOGGLE, L"Enable/Disable");
    AppendMenu(m_contextMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenu(m_contextMenu, MF_STRING, ID_MENU_SETTINGS, L"Open Config File");
    AppendMenu(m_contextMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenu(m_contextMenu, MF_STRING, ID_MENU_EXIT, L"Exit");
}

/**
 * @brief 处理Windows消息
 * @param uMsg 消息类型
 * @param wParam 消息参数1
 * @param lParam 消息参数2
 * @return bool 如果消息被处理返回 true，否则返回 false
 *
 * 处理的消息类型：
 * - WM_TRAY_CALLBACK: 托盘图标事件（左键点击、右键点击）
 * - WM_COMMAND: 菜单命令
 */
bool SystemTray::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_TRAY_CALLBACK) {
        switch (LOWORD(lParam)) {
        case WM_LBUTTONUP:
            OnTrayIconClicked(); // 左键点击
            return true;
        case WM_RBUTTONUP:
            ShowContextMenu();   // 右键点击
            return true;
        }
    } else if (uMsg == WM_COMMAND) {
        OnMenuCommand(LOWORD(wParam)); // 菜单命令
        return true;
    }
    return false;
}

/**
 * @brief 显示右键上下文菜单
 *
 * 显示流程：
 * 1. 获取鼠标位置
 * 2. 设置前台窗口（Windows要求）
 * 3. 显示弹出菜单
 * 4. 发送 WM_NULL 消息进行清理（Windows要求）
 */
void SystemTray::ShowContextMenu() {
    if (!m_contextMenu) return;

    POINT pt;
    GetCursorPos(&pt);

    // 设置前台窗口，这是Windows正确显示菜单的必要步骤
    SetForegroundWindow(m_hwnd);

    TrackPopupMenu(m_contextMenu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, m_hwnd, nullptr);

    // 发送 WM_NULL 消息进行清理，这是Windows的要求
    PostMessage(m_hwnd, WM_NULL, 0, 0);
}

/**
 * @brief 处理托盘图标左键点击事件
 *
 * 点击效果：
 * 1. 切换功能启用/禁用状态
 * 2. 保存配置到文件
 * 3. 更新工具提示文本
 * 4. 显示气球提示通知用户
 * 5. 记录日志
 */
void SystemTray::OnTrayIconClicked() {
    // 切换启用状态
    auto& config = ConfigManager::GetInstance();
    auto currentConfig = config.GetConfig();
    currentConfig.enabled = !currentConfig.enabled;
    config.SetConfig(currentConfig);
    config.SaveConfig();

    std::string status = currentConfig.enabled ? "Enabled" : "Disabled";
    UpdateTooltip("Three Finger Drag C++ - " + status);
    ShowBalloonTip("Three Finger Drag", "Three finger drag is now " + status);

    Logger::GetInstance().Log("Three finger drag " + status + " via tray click");
}

/**
 * @brief 处理菜单命令
 * @param menuId 菜单项ID
 *
 * 支持的菜单命令：
 * - ID_MENU_TOGGLE: 切换启用/禁用
 * - ID_MENU_SETTINGS: 打开配置文件
 * - ID_MENU_EXIT: 退出应用程序
 */
void SystemTray::OnMenuCommand(UINT menuId) {
    switch (menuId) {
    case ID_MENU_TOGGLE:
        OnTrayIconClicked(); // 复用左键点击的切换逻辑
        break;

    case ID_MENU_SETTINGS: {
        // 使用默认文本编辑器打开配置文件
        char configPath[MAX_PATH];
        if (SUCCEEDED(SHGetFolderPathA(nullptr, CSIDL_APPDATA, nullptr, 0, configPath))) {
            std::string fullPath = std::string(configPath) + "\\MouseLikeTouchPadCpp\\config.txt";
            ShellExecuteA(nullptr, "open", fullPath.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        }
        break;
    }

    case ID_MENU_EXIT:
        Logger::GetInstance().Log("Exit requested from system tray");
        PostMessage(m_hwnd, WM_DESTROY, 0, 0); // 发送销毁消息退出应用
        break;
    }
}

/**
 * @brief 更新托盘图标的工具提示文本
 * @param text 新的工具提示文本
 */
void SystemTray::UpdateTooltip(const std::string& text) {
    if (!m_isVisible) return;

    std::wstring wtext(text.begin(), text.end());
    wcscpy_s(m_nid.szTip, sizeof(m_nid.szTip) / sizeof(WCHAR), wtext.c_str());
    m_nid.uFlags = NIF_TIP;
    Shell_NotifyIcon(NIM_MODIFY, &m_nid);
}

/**
 * @brief 显示气球提示（系统通知）
 * @param title 提示标题
 * @param text 提示内容
 *
 * 在系统托盘图标旁显示一个临时的气球提示，用于通知用户状态变化
 */
void SystemTray::ShowBalloonTip(const std::string& title, const std::string& text) {
    if (!m_isVisible) return;

    m_nid.uFlags = NIF_INFO;
    m_nid.dwInfoFlags = NIIF_INFO; // 使用信息图标

    std::wstring wtitle(title.begin(), title.end());
    std::wstring wtext(text.begin(), text.end());

    wcscpy_s(m_nid.szInfoTitle, sizeof(m_nid.szInfoTitle) / sizeof(WCHAR), wtitle.c_str());
    wcscpy_s(m_nid.szInfo, sizeof(m_nid.szInfo) / sizeof(WCHAR), wtext.c_str());

    Shell_NotifyIcon(NIM_MODIFY, &m_nid);
}