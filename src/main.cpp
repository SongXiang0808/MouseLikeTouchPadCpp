#include <windows.h>
#include <iostream>
#include <memory>
#include "common.h"
#include "logger.h"
#include "touchpad_helper.h"
#include "three_finger_drag.h"
#include "config_manager.h"
#include "system_tray.h"
#include "mouse_operations.h"

class Application {
public:
    static Application& GetInstance() {
        static Application instance;
        return instance;
    }

    bool Initialize() {
        // Load configuration
        ConfigManager::GetInstance().LoadConfig();
        auto& config = ConfigManager::GetInstance().GetConfig();

        // Initialize logger
        Logger::GetInstance().SetLogToFile(config.logToFile);
        Logger::GetInstance().Log("Application starting...");

        // Check if functionality is enabled
        if (!config.enabled) {
            Logger::GetInstance().Log("Three finger drag is disabled in configuration");
        }

        // Check if touchpad exists
        if (!TouchpadHelper::TouchpadExists()) {
            Logger::GetInstance().Log("No precision touchpad found!");
            return false;
        }

        // Create hidden window for message handling
        if (!CreateMessageWindow()) {
            Logger::GetInstance().Log("Failed to create message window");
            return false;
        }

        // Initialize touchpad helper
        if (!TouchpadHelper::GetInstance().Initialize(m_hwnd)) {
            Logger::GetInstance().Log("Failed to initialize touchpad helper");
            return false;
        }

        // Initialize three finger drag
        m_threeFingerDrag = std::make_unique<ThreeFingerDrag>();

        // Set touchpad callback
        TouchpadHelper::GetInstance().SetCallback([this](const TouchpadContact* contacts, size_t count, long long elapsed) {
            auto& config = ConfigManager::GetInstance().GetConfig();
            if (config.enabled && m_threeFingerDrag) {
                m_threeFingerDrag->OnTouchpadContact(contacts, count, elapsed);
            }
        });

        // Initialize system tray
        m_systemTray = std::make_unique<SystemTray>();
        if (!m_systemTray->Initialize(m_hwnd)) {
            Logger::GetInstance().Log("Failed to initialize system tray");
            return false;
        }

        // Set up a timer for periodic input checking (every 10ms)
        SetTimer(m_hwnd, 1, 10, nullptr);

        Logger::GetInstance().Log("Application initialized successfully");
        return true;
    }

    void Run() {
        MSG msg;
        while (GetMessage(&msg, nullptr, 0, 0)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    void Shutdown() {
        if (m_systemTray) {
            m_systemTray->Shutdown();
        }

        TouchpadHelper::GetInstance().Shutdown();

        if (m_hwnd) {
            DestroyWindow(m_hwnd);
            m_hwnd = nullptr;
        }

        Logger::GetInstance().Log("Application shutting down");
    }

    HWND GetMainWindow() const { return m_hwnd; }

private:
    HWND m_hwnd = nullptr;
    std::unique_ptr<ThreeFingerDrag> m_threeFingerDrag;
    std::unique_ptr<SystemTray> m_systemTray;

    bool CreateMessageWindow() {
        WNDCLASS wc = {};
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.lpszClassName = L"MouseLikeTouchPadCpp";

        if (!RegisterClass(&wc)) {
            return false;
        }

        m_hwnd = CreateWindow(
            L"MouseLikeTouchPadCpp",
            L"Three Finger Drag",
            0, 0, 0, 0, 0,
            HWND_MESSAGE,
            nullptr,
            GetModuleHandle(nullptr),
            this
        );

        return m_hwnd != nullptr;
    }

    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        Application* app = nullptr;

        if (uMsg == WM_CREATE) {
            CREATESTRUCT* cs = reinterpret_cast<CREATESTRUCT*>(lParam);
            app = static_cast<Application*>(cs->lpCreateParams);
            SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(app));
        } else {
            app = reinterpret_cast<Application*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
        }

        if (app) {
            return app->HandleMessage(hwnd, uMsg, wParam, lParam);
        }

        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }

    LRESULT HandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        switch (uMsg) {
        case WM_INPUT:
            Logger::GetInstance().Log("WM_INPUT message received");
            TouchpadHelper::GetInstance().ProcessRawInput(wParam, lParam);
            return 0;

        case WM_TIMER:
            // Handle timer messages for periodic processing
            if (m_threeFingerDrag) {
                // Trigger periodic contact checking
                TouchpadHelper::GetInstance().ProcessRawInput(0, 0);
            }
            return 0;

        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        default:
            if (m_systemTray && m_systemTray->HandleMessage(uMsg, wParam, lParam)) {
                return 0;
            }
            break;
        }

        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
};

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    Application& app = Application::GetInstance();

    if (!app.Initialize()) {
        std::wcerr << L"Failed to initialize application" << std::endl;
        return 1;
    }

    app.Run();
    app.Shutdown();

    return 0;
}