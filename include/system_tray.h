/**
 * @file system_tray.h
 * @brief 系统托盘图标管理头文件
 * @author MouseLikeTouchPad项目组
 *
 * 提供Windows系统托盘图标的创建、管理和交互功能，包括右键菜单、气球提示等
 */

#pragma once

#include "common.h"
#include <windows.h>
#include <shellapi.h>

/**
 * @brief 系统托盘管理类
 *
 * 负责应用程序的系统托盘图标管理，提供以下功能：
 * - 托盘图标的创建和销毁
 * - 右键上下文菜单的显示和处理
 * - 工具提示文本的更新
 * - 气球提示消息的显示
 * - 用户交互事件的处理（点击、右键等）
 */
class SystemTray {
public:
    /**
     * @brief 构造函数
     *
     * 初始化成员变量，但不创建托盘图标（需调用Initialize）
     */
    SystemTray();

    /**
     * @brief 析构函数
     *
     * 清理资源，移除托盘图标和上下文菜单
     */
    ~SystemTray();

    /**
     * @brief 初始化系统托盘图标
     * @param hwnd 主窗口句柄，用于接收托盘图标的消息
     * @return 初始化成功返回true，失败返回false
     *
     * 创建托盘图标、设置图标样式并显示在系统托盘中
     */
    bool Initialize(HWND hwnd);

    /**
     * @brief 关闭托盘功能
     *
     * 移除托盘图标并清理相关资源
     */
    void Shutdown();

    /**
     * @brief 处理托盘图标相关的窗口消息
     * @param uMsg 消息类型
     * @param wParam 消息参数1
     * @param lParam 消息参数2
     * @return 消息已处理返回true，否则返回false
     *
     * 处理来自托盘图标的各种事件，如点击、右键、菜单选择等
     */
    bool HandleMessage(UINT uMsg, WPARAM wParam, LPARAM lParam);

    /**
     * @brief 更新托盘图标的工具提示文本
     * @param text 新的提示文本（鼠标悬停时显示）
     */
    void UpdateTooltip(const std::string& text);

    /**
     * @brief 显示气球提示消息
     * @param title 提示标题
     * @param text 提示内容
     *
     * 在托盘图标附近显示一个临时的气球提示框
     */
    void ShowBalloonTip(const std::string& title, const std::string& text);

private:
    static const UINT WM_TRAY_CALLBACK = WM_USER + 1;  ///< 托盘图标回调消息ID
    static const UINT ID_TRAY_ICON = 1001;             ///< 托盘图标的唯一标识符

    // 菜单项ID常量
    static const UINT ID_MENU_TOGGLE = 2001;    ///< "启用/禁用"菜单项ID
    static const UINT ID_MENU_SETTINGS = 2002;  ///< "设置"菜单项ID
    static const UINT ID_MENU_EXIT = 2003;      ///< "退出"菜单项ID

    HWND m_hwnd;                ///< 关联的主窗口句柄
    NOTIFYICONDATA m_nid;       ///< 托盘图标数据结构
    HMENU m_contextMenu;        ///< 右键上下文菜单句柄

    bool m_isVisible;           ///< 托盘图标是否可见

    /**
     * @brief 创建右键上下文菜单
     *
     * 构建包含"启用/禁用"、"设置"、"退出"等选项的弹出菜单
     */
    void CreateContextMenu();

    /**
     * @brief 显示右键上下文菜单
     *
     * 在鼠标位置显示上下文菜单，并处理菜单项的选择
     */
    void ShowContextMenu();

    /**
     * @brief 处理托盘图标点击事件
     *
     * 响应用户的左键点击操作（可用于切换功能状态等）
     */
    void OnTrayIconClicked();

    /**
     * @brief 处理菜单命令
     * @param menuId 被选中的菜单项ID
     *
     * 根据用户选择的菜单项执行相应的操作
     */
    void OnMenuCommand(UINT menuId);
};