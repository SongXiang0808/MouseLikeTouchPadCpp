#pragma once

#include "common.h"
#include <windows.h>
#include <shellapi.h>

class SystemTray {
public:
    SystemTray();
    ~SystemTray();

    bool Initialize(HWND hwnd);
    void Shutdown();
    bool HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

    void UpdateTooltip(const std::string& text);
    void ShowBalloonTip(const std::string& title, const std::string& text);

private:
    static const UINT WM_TRAY_CALLBACK = WM_USER + 1;
    static const UINT ID_TRAY_ICON = 1001;

    // Menu item IDs
    static const UINT ID_MENU_TOGGLE = 2001;
    static const UINT ID_MENU_SETTINGS = 2002;
    static const UINT ID_MENU_EXIT = 2003;

    HWND m_hwnd;
    NOTIFYICONDATA m_nid;
    HMENU m_contextMenu;

    bool m_isVisible;

    void CreateContextMenu();
    void ShowContextMenu();
    void OnTrayIconClicked();
    void OnMenuCommand(UINT menuId);
};