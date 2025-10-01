#include "system_tray.h"
#include "logger.h"
#include "config_manager.h"
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <string>

SystemTray::SystemTray()
    : m_hwnd(nullptr)
    , m_contextMenu(nullptr)
    , m_isVisible(false) {
    ZeroMemory(&m_nid, sizeof(m_nid));
}

SystemTray::~SystemTray() {
    Shutdown();
}

bool SystemTray::Initialize(HWND hwnd) {
    m_hwnd = hwnd;

    // Initialize the NOTIFYICONDATA structure
    m_nid.cbSize = sizeof(NOTIFYICONDATA);
    m_nid.hWnd = hwnd;
    m_nid.uID = ID_TRAY_ICON;
    m_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    m_nid.uCallbackMessage = WM_TRAY_CALLBACK;

    // Load default icon (use application icon)
    m_nid.hIcon = LoadIcon(GetModuleHandle(nullptr), IDI_APPLICATION);

    // Set tooltip
    wcscpy_s(m_nid.szTip, sizeof(m_nid.szTip) / sizeof(WCHAR), L"Three Finger Drag C++");

    // Add the icon to the system tray
    if (!Shell_NotifyIcon(NIM_ADD, &m_nid)) {
        Logger::GetInstance().Log("Failed to add system tray icon");
        return false;
    }

    CreateContextMenu();
    m_isVisible = true;

    Logger::GetInstance().Log("System tray initialized successfully");
    return true;
}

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

void SystemTray::CreateContextMenu() {
    m_contextMenu = CreatePopupMenu();
    if (!m_contextMenu) return;

    AppendMenu(m_contextMenu, MF_STRING, ID_MENU_TOGGLE, L"Enable/Disable");
    AppendMenu(m_contextMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenu(m_contextMenu, MF_STRING, ID_MENU_SETTINGS, L"Open Config File");
    AppendMenu(m_contextMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenu(m_contextMenu, MF_STRING, ID_MENU_EXIT, L"Exit");
}

bool SystemTray::HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_TRAY_CALLBACK) {
        switch (LOWORD(lParam)) {
        case WM_LBUTTONUP:
            OnTrayIconClicked();
            return true;
        case WM_RBUTTONUP:
            ShowContextMenu();
            return true;
        }
    } else if (uMsg == WM_COMMAND) {
        OnMenuCommand(LOWORD(wParam));
        return true;
    }
    return false;
}

void SystemTray::ShowContextMenu() {
    if (!m_contextMenu) return;

    POINT pt;
    GetCursorPos(&pt);

    // Required for proper menu behavior
    SetForegroundWindow(m_hwnd);

    TrackPopupMenu(m_contextMenu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, m_hwnd, nullptr);

    // Required cleanup
    PostMessage(m_hwnd, WM_NULL, 0, 0);
}

void SystemTray::OnTrayIconClicked() {
    // Toggle enabled state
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

void SystemTray::OnMenuCommand(UINT menuId) {
    switch (menuId) {
    case ID_MENU_TOGGLE:
        OnTrayIconClicked();
        break;

    case ID_MENU_SETTINGS: {
        // Open config file with default text editor
        char configPath[MAX_PATH];
        if (SUCCEEDED(SHGetFolderPathA(nullptr, CSIDL_APPDATA, nullptr, 0, configPath))) {
            std::string fullPath = std::string(configPath) + "\\MouseLikeTouchPadCpp\\config.txt";
            ShellExecuteA(nullptr, "open", fullPath.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
        }
        break;
    }

    case ID_MENU_EXIT:
        Logger::GetInstance().Log("Exit requested from system tray");
        PostMessage(m_hwnd, WM_DESTROY, 0, 0);
        break;
    }
}

void SystemTray::UpdateTooltip(const std::string& text) {
    if (!m_isVisible) return;

    std::wstring wtext(text.begin(), text.end());
    wcscpy_s(m_nid.szTip, sizeof(m_nid.szTip) / sizeof(WCHAR), wtext.c_str());
    m_nid.uFlags = NIF_TIP;
    Shell_NotifyIcon(NIM_MODIFY, &m_nid);
}

void SystemTray::ShowBalloonTip(const std::string& title, const std::string& text) {
    if (!m_isVisible) return;

    m_nid.uFlags = NIF_INFO;
    m_nid.dwInfoFlags = NIIF_INFO;

    std::wstring wtitle(title.begin(), title.end());
    std::wstring wtext(text.begin(), text.end());

    wcscpy_s(m_nid.szInfoTitle, sizeof(m_nid.szInfoTitle) / sizeof(WCHAR), wtitle.c_str());
    wcscpy_s(m_nid.szInfo, sizeof(m_nid.szInfo) / sizeof(WCHAR), wtext.c_str());

    Shell_NotifyIcon(NIM_MODIFY, &m_nid);
}