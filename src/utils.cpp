/**
 * @file utils.cpp
 * @brief 实用工具函数实现
 * @author Three Finger Drag C++ Team
 *
 * 提供各种辅助功能函数
 */

#include "utils.h"
#include <windows.h>

namespace Utils {
    /**
     * @brief 检查当前进程是否以管理员权限运行
     * @return bool 如果以管理员权限运行返回 true，否则返回 false
     *
     * 工作原理：
     * 1. 获取当前进程的访问令牌
     * 2. 查询令牌的提升信息
     * 3. 检查 TokenIsElevated 标志
     *
     * 此函数用于判断程序是否有足够的权限执行某些操作
     */
    bool IsElevated() {
        BOOL isElevated = FALSE;
        HANDLE hToken = nullptr;

        // 打开当前进程的访问令牌
        if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &hToken)) {
            TOKEN_ELEVATION elevation;
            DWORD cbSize = sizeof(TOKEN_ELEVATION);

            // 查询令牌提升信息
            if (GetTokenInformation(hToken, TokenElevation, &elevation, sizeof(elevation), &cbSize)) {
                isElevated = elevation.TokenIsElevated;
            }
            CloseHandle(hToken);
        }

        return isElevated == TRUE;
    }
}