/**
 * @file main.cpp
 * @brief 主程序入口，管理应用程序生命周期和消息循环
 * @author MouseLikeTouchPad Project
 *
 * 本文件包含应用程序的核心逻辑，负责：
 * - 初始化所有组件（配置、日志、触摸板、系统托盘等）
 * - 创建消息窗口处理Windows消息
 * - 管理触摸板回调和三指拖拽功能
 * - 运行主消息循环
 */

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

/**
 * @brief 应用程序主类，使用单例模式管理整个应用程序
 *
 * 负责协调各个组件的初始化、消息处理和清理工作
 */
class Application {
public:
    /**
     * @brief 获取应用程序单例实例
     * @return Application& 应用程序实例引用
     */
    static Application& GetInstance() {
        static Application instance;
        return instance;
    }

    /**
     * @brief 初始化应用程序的所有组件
     * @return bool 初始化成功返回true，失败返回false
     *
     * 初始化流程：
     * 1. 加载配置文件
     * 2. 初始化日志系统
     * 3. 检测精密触摸板是否存在
     * 4. 创建隐藏消息窗口
     * 5. 初始化触摸板辅助器
     * 6. 初始化三指拖拽功能
     * 7. 设置触摸板回调函数
     * 8. 初始化系统托盘
     * 9. 启动定时器进行周期性检查
     */
    bool Initialize() {
        // 加载配置文件
        ConfigManager::GetInstance().LoadConfig();
        auto& config = ConfigManager::GetInstance().GetConfig();

        // 初始化日志系统
        Logger::GetInstance().SetLogToFile(config.logToFile);
        Logger::GetInstance().Log("Application starting...");

        // 检查功能是否启用
        if (!config.enabled) {
            Logger::GetInstance().Log("Three finger drag is disabled in configuration");
        }

        // 检查精密触摸板是否存在
        if (!TouchpadHelper::TouchpadExists()) {
            Logger::GetInstance().Log("No precision touchpad found!");
            return false;
        }

        // 创建隐藏的消息窗口用于处理Windows消息
        if (!CreateMessageWindow()) {
            Logger::GetInstance().Log("Failed to create message window");
            return false;
        }

        // 初始化触摸板辅助器
        if (!TouchpadHelper::GetInstance().Initialize(m_hwnd)) {
            Logger::GetInstance().Log("Failed to initialize touchpad helper");
            return false;
        }

        // 初始化三指拖拽功能模块
        m_threeFingerDrag = std::make_unique<ThreeFingerDrag>();

        // 设置触摸板数据回调函数
        // 当接收到触摸点数据时，会调用三指拖拽模块进行处理
        TouchpadHelper::GetInstance().SetCallback([this](const TouchpadContact* contacts, size_t count, long long elapsed) {
            auto& config = ConfigManager::GetInstance().GetConfig();
            if (config.enabled && m_threeFingerDrag) {
                m_threeFingerDrag->OnTouchpadContact(contacts, count, elapsed);
            }
        });

        // 初始化系统托盘图标
        m_systemTray = std::make_unique<SystemTray>();
        if (!m_systemTray->Initialize(m_hwnd)) {
            Logger::GetInstance().Log("Failed to initialize system tray");
            return false;
        }

        // 设置定时器，每10ms触发一次，用于周期性输入检查
        SetTimer(m_hwnd, 1, 10, nullptr);

        Logger::GetInstance().Log("Application initialized successfully");
        return true;
    }

    /**
     * @brief 运行应用程序主消息循环
     *
     * 进入Windows消息循环，持续处理系统消息
     * 直到收到WM_QUIT消息为止
     */
    void Run() {
        MSG msg;
        while (GetMessage(&msg, nullptr, 0, 0)) {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    /**
     * @brief 关闭应用程序，清理所有资源
     *
     * 按顺序清理：
     * 1. 系统托盘
     * 2. 触摸板辅助器
     * 3. 消息窗口
     */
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

    /**
     * @brief 获取主窗口句柄
     * @return HWND 主窗口句柄
     */
    HWND GetMainWindow() const { return m_hwnd; }

private:
    HWND m_hwnd = nullptr;                                    ///< 消息窗口句柄
    std::unique_ptr<ThreeFingerDrag> m_threeFingerDrag;       ///< 三指拖拽功能模块
    std::unique_ptr<SystemTray> m_systemTray;                 ///< 系统托盘模块

    /**
     * @brief 创建隐藏的消息窗口
     * @return bool 成功返回true，失败返回false
     *
     * 创建HWND_MESSAGE类型的窗口，仅用于接收消息，不显示UI
     * 主要用于接收WM_INPUT原始输入消息和定时器消息
     */
    bool CreateMessageWindow() {
        WNDCLASS wc = {};
        wc.lpfnWndProc = WindowProc;
        wc.hInstance = GetModuleHandle(nullptr);
        wc.lpszClassName = L"MouseLikeTouchPadCpp";

        if (!RegisterClass(&wc)) {
            return false;
        }

        // 创建仅用于消息处理的隐藏窗口
        m_hwnd = CreateWindow(
            L"MouseLikeTouchPadCpp",
            L"Three Finger Drag",
            0, 0, 0, 0, 0,
            HWND_MESSAGE,  // 创建消息窗口
            nullptr,
            GetModuleHandle(nullptr),
            this
        );

        return m_hwnd != nullptr;
    }

    /**
     * @brief 静态窗口过程函数
     * @param hwnd 窗口句柄
     * @param uMsg 消息类型
     * @param wParam 消息参数1
     * @param lParam 消息参数2
     * @return LRESULT 消息处理结果
     *
     * 负责将窗口消息路由到对应的Application实例
     */
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        Application* app = nullptr;

        if (uMsg == WM_CREATE) {
            // 窗口创建时，保存Application实例指针到窗口用户数据
            CREATESTRUCT* cs = reinterpret_cast<CREATESTRUCT*>(lParam);
            app = static_cast<Application*>(cs->lpCreateParams);
            SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(app));
        } else {
            // 从窗口用户数据中获取Application实例指针
            app = reinterpret_cast<Application*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
        }

        if (app) {
            return app->HandleMessage(hwnd, uMsg, wParam, lParam);
        }

        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }

    /**
     * @brief 处理Windows消息
     * @param hwnd 窗口句柄
     * @param uMsg 消息类型
     * @param wParam 消息参数1
     * @param lParam 消息参数2
     * @return LRESULT 消息处理结果
     *
     * 处理的关键消息：
     * - WM_INPUT: 原始输入数据（触摸板数据）
     * - WM_TIMER: 定时器消息，用于周期性触发触摸板数据处理
     * - WM_DESTROY: 窗口销毁消息
     * - 系统托盘相关消息
     */
    LRESULT HandleMessage(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
        switch (uMsg) {
        case WM_INPUT:
            // 接收到原始输入数据（HID触摸板数据）
            Logger::GetInstance().Log("WM_INPUT message received");
            TouchpadHelper::GetInstance().ProcessRawInput(wParam, lParam);
            return 0;

        case WM_TIMER:
            // 定时器触发，周期性处理触摸板输入
            // 即使没有新的WM_INPUT消息，也会触发处理以保持状态更新
            if (m_threeFingerDrag) {
                TouchpadHelper::GetInstance().ProcessRawInput(0, 0);
            }
            return 0;

        case WM_DESTROY:
            // 窗口销毁，退出消息循环
            PostQuitMessage(0);
            return 0;

        default:
            // 尝试让系统托盘处理消息
            if (m_systemTray && m_systemTray->HandleMessage(uMsg, wParam, lParam)) {
                return 0;
            }
            break;
        }

        return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
};

/**
 * @brief Windows应用程序入口点
 * @param hInstance 当前实例句柄
 * @param hPrevInstance 前一个实例句柄（已废弃，总是NULL）
 * @param lpCmdLine 命令行参数
 * @param nCmdShow 窗口显示方式
 * @return int 应用程序退出码，0表示成功
 */
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    Application& app = Application::GetInstance();

    // 初始化应用程序
    if (!app.Initialize()) {
        std::wcerr << L"Failed to initialize application" << std::endl;
        return 1;
    }

    // 运行主消息循环
    app.Run();

    // 清理资源
    app.Shutdown();

    return 0;
}