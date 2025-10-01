/**
 * @file hid_api.h
 * @brief HID API兼容性封装头文件
 * @author MouseLikeTouchPad项目组
 *
 * 为MinGW编译器提供Windows HID API的声明和定义，解决MinGW标准库中
 * HID相关定义缺失或不完整的问题。该文件包含了访问触摸板等HID设备所需的
 * 所有数据结构、常量和函数声明。
 */

#pragma once

#include <windows.h>

// 为MinGW兼容性定义NTSTATUS类型
#ifndef NTSTATUS
typedef LONG NTSTATUS;  ///< NT状态码类型，用于HID API的返回值
#endif

// HID API 常量定义
#define HIDP_STATUS_SUCCESS                 ((NTSTATUS)0x00110000)  ///< HID操作成功状态码
#define HID_USAGE_PAGE_DIGITIZER           0x0D  ///< 数字化仪用途页（触摸板属于此类）
#define HID_USAGE_TOUCHPAD                 0x05  ///< 触摸板用途ID
#define HID_USAGE_SCAN_TIME                0x56  ///< 扫描时间戳用途ID
#define HID_USAGE_CONTACT_COUNT            0x54  ///< 触摸点数量用途ID
#define HID_USAGE_CONTACT_ID               0x51  ///< 触摸点ID用途ID
#define HID_USAGE_PAGE_GENERIC             0x01  ///< 通用用途页
#define HID_USAGE_X                        0x30  ///< X坐标用途ID
#define HID_USAGE_Y                        0x31  ///< Y坐标用途ID

#ifdef __cplusplus
extern "C" {
#endif

// 前向声明
typedef struct _HIDP_PREPARSED_DATA *PHIDP_PREPARSED_DATA;  ///< 预解析的HID设备描述符数据指针

/**
 * @brief HID报告类型枚举
 *
 * 定义HID设备支持的三种报告类型
 */
typedef enum _HIDP_REPORT_TYPE {
    HidP_Input,   ///< 输入报告（设备到主机）
    HidP_Output,  ///< 输出报告（主机到设备）
    HidP_Feature  ///< 特性报告（双向配置数据）
} HIDP_REPORT_TYPE;

// HID 结构体定义 - 仅在未定义时定义，避免重复定义
#ifndef _HIDP_CAPS_
#define _HIDP_CAPS_
/**
 * @brief HID设备能力结构体
 *
 * 描述HID设备的基本能力和特性，包括用途页、报告长度、按钮和值的数量等
 */
typedef struct _HIDP_CAPS {
    USHORT Usage;                        ///< 设备用途（如HID_USAGE_TOUCHPAD）
    USHORT UsagePage;                    ///< 用途页（如HID_USAGE_PAGE_DIGITIZER）
    USHORT InputReportByteLength;        ///< 输入报告长度（字节）
    USHORT OutputReportByteLength;       ///< 输出报告长度（字节）
    USHORT FeatureReportByteLength;      ///< 特性报告长度（字节）
    USHORT Reserved[17];                 ///< 保留字段
    USHORT NumberLinkCollectionNodes;    ///< 链接集合节点数量
    USHORT NumberInputButtonCaps;        ///< 输入按钮能力数量
    USHORT NumberInputValueCaps;         ///< 输入值能力数量
    USHORT NumberInputDataIndices;       ///< 输入数据索引数量
    USHORT NumberOutputButtonCaps;       ///< 输出按钮能力数量
    USHORT NumberOutputValueCaps;        ///< 输出值能力数量
    USHORT NumberOutputDataIndices;      ///< 输出数据索引数量
    USHORT NumberFeatureButtonCaps;      ///< 特性按钮能力数量
    USHORT NumberFeatureValueCaps;       ///< 特性值能力数量
    USHORT NumberFeatureDataIndices;     ///< 特性数据索引数量
} HIDP_CAPS, *PHIDP_CAPS;
#endif

#ifndef _HIDP_VALUE_CAPS_
#define _HIDP_VALUE_CAPS_
/**
 * @brief HID值能力结构体
 *
 * 描述HID设备中某个值（如坐标、压力等）的属性，包括逻辑/物理范围、
 * 单位、用途等详细信息。用于解析触摸板的坐标、触摸点数量等数值型数据。
 */
typedef struct _HIDP_VALUE_CAPS {
    USHORT UsagePage;            ///< 用途页
    UCHAR ReportID;              ///< 报告ID
    BOOLEAN IsAlias;             ///< 是否为别名
    USHORT BitField;             ///< 位字段属性
    USHORT LinkCollection;       ///< 链接集合索引
    USHORT LinkUsage;            ///< 链接用途
    USHORT LinkUsagePage;        ///< 链接用途页
    BOOLEAN IsRange;             ///< 是否为用途范围（而非单个用途）
    BOOLEAN IsStringRange;       ///< 是否为字符串范围
    BOOLEAN IsDesignatorRange;   ///< 是否为指示符范围
    BOOLEAN IsAbsolute;          ///< 是否为绝对值（相对于相对值）
    BOOLEAN HasNull;             ///< 是否有空值状态
    UCHAR Reserved;              ///< 保留字段
    USHORT BitSize;              ///< 值的位大小
    USHORT ReportCount;          ///< 报告中的值数量
    USHORT Reserved2[5];         ///< 保留字段2
    ULONG UnitsExp;              ///< 单位指数
    ULONG Units;                 ///< 单位
    LONG LogicalMin;             ///< 逻辑最小值（原始数据范围下限）
    LONG LogicalMax;             ///< 逻辑最大值（原始数据范围上限）
    LONG PhysicalMin;            ///< 物理最小值（实际物理量范围下限）
    LONG PhysicalMax;            ///< 物理最大值（实际物理量范围上限）
    union {
        /**
         * @brief 范围模式下的用途信息
         *
         * 当IsRange为TRUE时使用，描述一个连续的用途范围
         */
        struct {
            USHORT UsageMin;         ///< 最小用途值
            USHORT UsageMax;         ///< 最大用途值
            USHORT StringMin;        ///< 最小字符串索引
            USHORT StringMax;        ///< 最大字符串索引
            USHORT DesignatorMin;    ///< 最小指示符索引
            USHORT DesignatorMax;    ///< 最大指示符索引
            USHORT DataIndexMin;     ///< 最小数据索引
            USHORT DataIndexMax;     ///< 最大数据索引
        } Range;
        /**
         * @brief 非范围模式下的用途信息
         *
         * 当IsRange为FALSE时使用，描述单个用途
         */
        struct {
            USHORT Usage;            ///< 用途值
            USHORT Reserved1;        ///< 保留
            USHORT StringIndex;      ///< 字符串索引
            USHORT Reserved2;        ///< 保留
            USHORT DesignatorIndex;  ///< 指示符索引
            USHORT Reserved3;        ///< 保留
            USHORT DataIndex;        ///< 数据索引
            USHORT Reserved4;        ///< 保留
        } NotRange;
    };
} HIDP_VALUE_CAPS, *PHIDP_VALUE_CAPS;
#endif

/**
 * @brief 获取HID设备能力
 * @param PreparsedData 预解析的设备描述符数据
 * @param Capabilities 输出参数，接收设备能力信息
 * @return 成功返回HIDP_STATUS_SUCCESS，失败返回错误代码
 *
 * 从预解析数据中提取设备的基本能力信息
 */
NTSTATUS WINAPI HidP_GetCaps(
    PHIDP_PREPARSED_DATA PreparsedData,
    PHIDP_CAPS Capabilities
);

/**
 * @brief 获取HID值能力数组
 * @param ReportType 报告类型（输入/输出/特性）
 * @param ValueCaps 输出参数，接收值能力信息数组
 * @param ValueCapsLength 输入/输出参数，传入数组大小，返回实际获取的能力数量
 * @param PreparsedData 预解析的设备描述符数据
 * @return 成功返回HIDP_STATUS_SUCCESS，失败返回错误代码
 *
 * 获取指定报告类型的所有值能力信息，用于了解设备支持的数值型数据项
 */
NTSTATUS WINAPI HidP_GetValueCaps(
    HIDP_REPORT_TYPE ReportType,
    PHIDP_VALUE_CAPS ValueCaps,
    PUSHORT ValueCapsLength,
    PHIDP_PREPARSED_DATA PreparsedData
);

/**
 * @brief 从HID报告中提取指定用途的值
 * @param ReportType 报告类型（输入/输出/特性）
 * @param UsagePage 用途页
 * @param LinkCollection 链接集合索引（通常为0）
 * @param Usage 用途ID（如HID_USAGE_X、HID_USAGE_CONTACT_COUNT等）
 * @param UsageValue 输出参数，接收提取的值
 * @param PreparsedData 预解析的设备描述符数据
 * @param Report 原始报告数据缓冲区
 * @param ReportLength 报告数据长度
 * @return 成功返回HIDP_STATUS_SUCCESS，失败返回错误代码
 *
 * 从触摸板的原始输入报告中解析出特定的数值，如触摸点坐标、触摸点数量等
 */
NTSTATUS WINAPI HidP_GetUsageValue(
    HIDP_REPORT_TYPE ReportType,
    USHORT UsagePage,
    USHORT LinkCollection,
    USHORT Usage,
    PULONG UsageValue,
    PHIDP_PREPARSED_DATA PreparsedData,
    PCHAR Report,
    ULONG ReportLength
);

#ifdef __cplusplus
}
#endif