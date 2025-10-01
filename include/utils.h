/**
 * @file utils.h
 * @brief 实用工具函数头文件
 * @author MouseLikeTouchPad项目组
 *
 * 提供各种通用的辅助工具函数，如权限检查、系统信息获取等
 */

#pragma once

/**
 * @brief 实用工具命名空间
 *
 * 包含与特定功能模块无关的通用工具函数
 */
namespace Utils {
    /**
     * @brief 检查当前进程是否以管理员权限运行
     * @return 如果具有管理员权限返回true，否则返回false
     *
     * 在Windows系统中，某些操作（如访问受保护的HID设备）需要管理员权限。
     * 该函数用于在程序启动时检查权限，并在必要时提示用户以管理员身份运行。
     */
    bool IsElevated();
}