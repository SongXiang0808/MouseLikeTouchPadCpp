#pragma once

#include <windows.h>

// Define NTSTATUS for MinGW compatibility
#ifndef NTSTATUS
typedef LONG NTSTATUS;
#endif

// HID API constants
#define HIDP_STATUS_SUCCESS                 ((NTSTATUS)0x00110000)
#define HID_USAGE_PAGE_DIGITIZER           0x0D
#define HID_USAGE_TOUCHPAD                 0x05
#define HID_USAGE_SCAN_TIME                0x56
#define HID_USAGE_CONTACT_COUNT            0x54
#define HID_USAGE_CONTACT_ID               0x51
#define HID_USAGE_PAGE_GENERIC             0x01
#define HID_USAGE_X                        0x30
#define HID_USAGE_Y                        0x31

#ifdef __cplusplus
extern "C" {
#endif

// Forward declarations
typedef struct _HIDP_PREPARSED_DATA *PHIDP_PREPARSED_DATA;

// Enums
typedef enum _HIDP_REPORT_TYPE {
    HidP_Input,
    HidP_Output,
    HidP_Feature
} HIDP_REPORT_TYPE;

// HID Structures - only define if not already defined
#ifndef _HIDP_CAPS_
#define _HIDP_CAPS_
typedef struct _HIDP_CAPS {
    USHORT Usage;
    USHORT UsagePage;
    USHORT InputReportByteLength;
    USHORT OutputReportByteLength;
    USHORT FeatureReportByteLength;
    USHORT Reserved[17];
    USHORT NumberLinkCollectionNodes;
    USHORT NumberInputButtonCaps;
    USHORT NumberInputValueCaps;
    USHORT NumberInputDataIndices;
    USHORT NumberOutputButtonCaps;
    USHORT NumberOutputValueCaps;
    USHORT NumberOutputDataIndices;
    USHORT NumberFeatureButtonCaps;
    USHORT NumberFeatureValueCaps;
    USHORT NumberFeatureDataIndices;
} HIDP_CAPS, *PHIDP_CAPS;
#endif

#ifndef _HIDP_VALUE_CAPS_
#define _HIDP_VALUE_CAPS_
typedef struct _HIDP_VALUE_CAPS {
    USHORT UsagePage;
    UCHAR ReportID;
    BOOLEAN IsAlias;
    USHORT BitField;
    USHORT LinkCollection;
    USHORT LinkUsage;
    USHORT LinkUsagePage;
    BOOLEAN IsRange;
    BOOLEAN IsStringRange;
    BOOLEAN IsDesignatorRange;
    BOOLEAN IsAbsolute;
    BOOLEAN HasNull;
    UCHAR Reserved;
    USHORT BitSize;
    USHORT ReportCount;
    USHORT Reserved2[5];
    ULONG UnitsExp;
    ULONG Units;
    LONG LogicalMin;
    LONG LogicalMax;
    LONG PhysicalMin;
    LONG PhysicalMax;
    union {
        struct {
            USHORT UsageMin;
            USHORT UsageMax;
            USHORT StringMin;
            USHORT StringMax;
            USHORT DesignatorMin;
            USHORT DesignatorMax;
            USHORT DataIndexMin;
            USHORT DataIndexMax;
        } Range;
        struct {
            USHORT Usage;
            USHORT Reserved1;
            USHORT StringIndex;
            USHORT Reserved2;
            USHORT DesignatorIndex;
            USHORT Reserved3;
            USHORT DataIndex;
            USHORT Reserved4;
        } NotRange;
    };
} HIDP_VALUE_CAPS, *PHIDP_VALUE_CAPS;
#endif

// Function declarations - Hid.dll functions that may be missing in MinGW
NTSTATUS WINAPI HidP_GetCaps(
    PHIDP_PREPARSED_DATA PreparsedData,
    PHIDP_CAPS Capabilities
);

NTSTATUS WINAPI HidP_GetValueCaps(
    HIDP_REPORT_TYPE ReportType,
    PHIDP_VALUE_CAPS ValueCaps,
    PUSHORT ValueCapsLength,
    PHIDP_PREPARSED_DATA PreparsedData
);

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