// ==WindhawkMod==
// @id              audioswap-plus-dots
// @name            AudioSwap Plus (Color Dots)
// @description     AudioSwap with colored-dot tray icons, a headset battery indicator and middle-click mute: cycle audio outputs from one tray icon, see your wireless headset's battery, mute instantly.
// @version         1.0.0
// @author          YOUR_NAME
// @github          https://github.com/YOUR_GITHUB_USERNAME
// @license         GPL-3.0-or-later
// @include         windhawk.exe
// @compilerOptions -lshell32 -lgdi32 -luser32 -lole32 -luuid -loleaut32 -lcomdlg32 -ladvapi32 -lcomctl32 -lhid -lsetupapi -lcfgmgr32
// ==/WindhawkMod==

// Based on AudioSwap 2.4.0 by BlackPaw (MIT License,
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/audioswap.wh.cpp).
// The Fractal Scape battery query and the Bluetooth battery property lookup are
// adapted from Taskbar Wireless Battery Widget by m417z (GPL-3.0-or-later,
// https://github.com/ramensoftware/windhawk-mods/blob/main/mods/taskbar-wireless-battery-widget.wh.cpp),
// which is itself based on BatteryHub. The combined work is therefore licensed
// under GPL-3.0-or-later.
//
// MIT notice for the AudioSwap portions:
//   Copyright (c) BlackPaw
//   Permission is hereby granted, free of charge, to any person obtaining a copy
//   of this software and associated documentation files (the "Software"), to deal
//   in the Software without restriction, including without limitation the rights
//   to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
//   copies of the Software, and to permit persons to whom the Software is
//   furnished to do so, subject to the following conditions: The above copyright
//   notice and this permission notice shall be included in all copies or
//   substantial portions of the Software. THE SOFTWARE IS PROVIDED "AS IS",
//   WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED.

// ==WindhawkModReadme==
/*
# AudioSwap Plus (Color Dots)

A fork of [AudioSwap](https://windhawk.net/mods/audioswap) that keeps its tray
icon for cycling audio outputs, and changes three things:

- **Colored dots instead of icons.** Each output slot gets a colored dot, so
  you can tell at a glance which output is active, even at tray-icon size.
  Pick the color per slot in Mod Settings, or choose *Custom color...* for any
  color.
- **Headset battery level** on the tray icon and in its tooltip, for the
  output that is currently active.
- **Middle-click to mute** the current output instantly. This replaces
  AudioSwap's middle-click volume slider.

This mod has its own tray icon and settings, so it can be installed next to
AudioSwap or AudioSwap Plus, but you'll usually want only one of them enabled.

## Mouse controls

| Action | Result |
|---|---|
| Left-click | Switch to the next output |
| Middle-click | Mute / unmute |
| Scroll wheel | Volume up / down in steps of 10% |
| Right-click | Menu (Mod Settings, Playback Settings, Windhawk) |

Muting replaces the dot with a red cross and shows *(Muted)* in the tooltip.

With the volume badge turned on, the dot (or cross) shrinks to sit above the
number. The number is hidden, and the dot shown full size, at the output's
usual volume:

- **Headsets** (outputs with "Headset" in their name): hidden at 60%.
- **All other outputs**: hidden at 100%.

At any other volume the number is shown. With
**Persistent Mute** turned on in Mod Settings, the mute stays on as you switch
outputs.

## Battery level

When the active output is a supported wireless headset, its battery level is
shown on the tray icon (see **Battery indicator** in the Windhawk Settings
tab) and in the tooltip, e.g. `Battery: 85% (charging)`. While the volume
number is shown on the icon, the battery is shown in the tooltip only.

Supported headsets:

- **Fractal Design Scape**, on its 2.4 GHz dongle or on its USB-C cable.
- **Bluetooth headsets** whose battery level Windows already shows under
  Settings > Bluetooth & devices.

Most USB-dongle headsets use their own protocol, and the mod has to support
each one. If yours isn't supported, the battery level just isn't shown.

Notes:

- The Scape is read through the same protocol as Fractal's Adjust software.
  The headset disconnects from the dongle while it's on its charging stand,
  so then the tooltip shows *Battery: headset off*.
- The battery level is matched to the active output through Windows' device
  container. If it doesn't show up although the headset is active, set
  **Show battery for** to *Any supported headset*.
- [Taskbar Wireless Battery Widget](https://windhawk.net/mods/taskbar-wireless-battery-widget)
  shows the battery levels of many more devices. If you use both, the headset
  is queried by both mods. This is harmless, but you can exclude the headset in
  either mod.

## How to use

1. Right-click the tray icon and select **Mod Settings**.
2. Assign two or more outputs to the slots and pick a dot color for each.
3. Click **Save and Apply**.
4. Choose the battery options in the Windhawk **Settings** tab of this mod.

## Credits

- [AudioSwap](https://windhawk.net/mods/audioswap) by
  [BlackPaw](https://github.com/BlackPaw21) (MIT): tray icon, output cycling,
  dashboard and mute handling.
- [Taskbar Wireless Battery Widget](https://windhawk.net/mods/taskbar-wireless-battery-widget)
  by [m417z](https://github.com/m417z) (GPL-3.0-or-later), based on
  [BatteryHub](https://git.krisgfx.com/krisgfx/Wireless-Device-Battery-Monitor):
  Fractal Scape protocol and Bluetooth battery lookup.
- [Taskbar Volume Control](https://windhawk.net/mods/taskbar-volume-control)
  by m417z: the middle-click-to-mute idea.

## Changelog

### 1.0.0
- Forked from AudioSwap 2.4.0.
- New: colored dots per output slot instead of icons, with preset colors or a
  custom color.
- New: mute replaces the dot with a red cross.
- New: the volume badge is hidden at 100% volume, or at 60% for outputs with
  "Headset" in their name.
- Removed: the Scroll to Swap mode. Left-click switches outputs, and scrolling
  always changes the volume.
- Removed: the battery bar. The battery level is shown as a percentage at the
  top of the icon, or in the tooltip only. While the volume number is shown,
  the battery is in the tooltip only.
- Changed: scrolling over the icon changes the volume in steps of 10% (was 2%).
- New: battery level of the active headset on the tray icon and in the tooltip
  (Fractal Scape, Bluetooth headsets).
- New: middle-click mutes / unmutes the current output.
- Removed: the middle-click volume slider popup.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- batteryIndicator: number
  $name: Battery indicator
  $description: How the headset's battery level is shown on the tray icon. The tooltip always shows it.
  $options:
  - number: Percentage at the top of the icon (tooltip only while the volume number is shown)
  - tooltip: Tooltip only
  - off: Don't read the battery
- batteryScope: activeOutput
  $name: Show battery for
  $options:
  - activeOutput: The headset that is the active output
  - always: Any supported headset, whichever output is active
- batteryPollSeconds: 60
  $name: Battery refresh interval (seconds, 15-600)
- batteryLowPercent: 15
  $name: Low battery threshold (%, 0-50)
  $description: At or below this level the battery number turns red.
- advancedMode: false
  $name: Advanced Mode
  $description: Shows the Device Priority panel in Mod Settings, letting you rank preferred devices for automatic slot assignment.
*/
// ==/WindhawkModSettings==

// Dashboard-level settings (device slots, icons, priority list) are managed via
// right-click → Mod Settings and persisted with Wh_SetStringValue / Wh_GetStringValue.
// The advancedMode flag above uses Wh_GetIntSetting, which reads from Windhawk's
// separate YAML store — no conflict with dashboard keys.

#define NOMINMAX

// 1. Core Windows
#include <windows.h>

// 2. Secondary Windows APIs
#include <shellapi.h>
#include <shobjidl.h>
#include <endpointvolume.h>
#include <commctrl.h>
#include <dwmapi.h>
#include <propkey.h>
#include <propsys.h>
#include <propvarutil.h>
#include <mmdeviceapi.h>
#include <propidl.h>
#include <functiondiscoverykeys_devpkey.h>
#include <commdlg.h>
#include <setupapi.h>
#include <devpropdef.h>
#include <cfgmgr32.h>
#include <hidsdi.h>

// 3. Windhawk Utilities
#include <windhawk_utils.h>

// 4. Standard C++
#include <algorithm>
#include <cmath>
#include <cwctype>
#include <vector>
#include <string>

// Stable GUID that gives our tray icon a process-independent identity.
// Windows uses this to track pin/unpin separately from windhawk.exe.
// Must differ from AudioSwap's GUID: both mods run from windhawk.exe, and the
// shell ties a GUID to one executable, so a shared GUID would let only one of
// the two icons appear.
static const GUID AUDIOSWAP_TRAY_GUID =
    {0xF301A33C, 0xF26C, 0x4FC3, {0xAC, 0xE1, 0x11, 0x6B, 0x34, 0x3D, 0x1A, 0x53}};

#define TRAY_ICON_ID         1
#define WM_TRAY_CALLBACK     (WM_USER + 1)
#define WM_UPDATE_TRAY_STATE (WM_USER + 2)
#define WM_UPDATE_HOOK_STATE (WM_USER + 4)
#define WM_SHOW_FILE_PICKER  (WM_USER + 5)  // lParam = bitmask of slots needing pickers
#define WM_RELOAD_ICONS      (WM_USER + 6)  // reload icons on tray thread (eliminates cross-thread handle race)
#define WM_RELOAD_ALL              (WM_USER + 7)  // full reload after dashboard save
#define WM_PRIORITY_DEVICE_ACTIVE  (WM_USER + 8)  // lParam = heap-alloc'd WCHAR* device ID
#define WM_REBIND_VOLUME_CALLBACK  (WM_USER + 9)  // rebind IAudioEndpointVolumeCallback after default-device change
#define WM_REFRESH_DEVICE_LIST     (WM_USER + 10) // refresh dashboard device combos after hot-plug
#define WM_EXTERNAL_MUTE           (WM_USER + 11)
#define WM_ACTIVATE_DASHBOARD      (WM_USER + 12)
#define WM_BATTERY_UPDATED         (WM_USER + 13) // battery thread has a new reading
#define TRAY_RECT_INIT_TIMER 99   // one-shot retry timer for Shell_NotifyIconGetRect
#define TRAY_WATCHDOG_TIMER  100  // periodic watchdog timer to verify tray icon presence

// Sentinel context GUID — distinguishes volume changes triggered by our own
// own mute toggles from external (volume keys / Action Center / other apps)
// when IAudioEndpointVolumeCallback::OnNotify fires.
static const GUID kVolumeChangeCtx =
    {0x9F2A1D8E, 0xC7B4, 0x4E63, {0x8A, 0x1F, 0x2D, 0x5B, 0x6E, 0x7C, 0x8D, 0x9F}};

#define MENU_OPEN_SETTINGS   9001
#define MENU_OPEN_WINDHAWK   9000
#define IDC_BTN_KOFI         9002
#define MENU_SOUND_SETTINGS  9003
#define IDC_PERSISTENT_MUTE  9004
#define IDC_SHOW_VOLUME_BADGE 9005

// With NOTIFYICON_VERSION_4 active Windows changes the tray notifications:
//   left-click  → NIN_SELECT       (instead of / alongside WM_LBUTTONUP)
//   right-click → WM_CONTEXTMENU   (instead of / alongside WM_RBUTTONUP)
//   keyboard    → NIN_KEYSELECT
// We accept both old and new forms so the icon behaves the same in either mode.
#ifndef NIN_SELECT
#define NIN_SELECT     (WM_USER + 0)
#endif
#ifndef NIN_KEYSELECT
#define NIN_KEYSELECT  (NIN_SELECT | 0x1)
#endif

#define MAX_DEVICE_SLOTS 6

const DWORD CLICK_DEBOUNCE_MS  = 500;

// ─── Battery state ────────────────────────────────────────────────────────────
// Written by the battery thread, read by the tray thread, both under
// g_batteryLock. g_batteryLock is a separate lock so a slow HID query never
// holds g_stateLock.

enum BatteryIndicator { BATT_IND_NUMBER = 1, BATT_IND_TOOLTIP, BATT_IND_OFF };

struct BatteryReading {
    bool  found     = false;  // a supported headset matched the scope
    bool  connected = false;  // false: dongle present, headset off / out of range
    int   percent   = -1;     // 0..100, -1 unknown
    bool  charging  = false;
    WCHAR name[64]  = {};
};

static CRITICAL_SECTION g_batteryLock;
static BatteryReading   g_battery;
static HANDLE           g_batteryThread    = nullptr;
static HANDLE           g_batteryStopEvent = nullptr;
static HANDLE           g_batteryWakeEvent = nullptr;
static volatile LONG    g_batteryIndicator = BATT_IND_NUMBER;
static volatile LONG    g_batteryAlways    = FALSE;   // scope: any headset vs. active output
static volatile LONG    g_batteryPollMs    = 60000;
static volatile LONG    g_batteryLowPct    = 15;
static DWORD            g_lastMiddleClickTime = 0;

// ─── Globals ──────────────────────────────────────────────────────────────────

static volatile LONG  g_isProcessingClick = 0;
static HANDLE         g_trayThread        = nullptr;
static HANDLE         g_workerThread      = nullptr;
static volatile HWND  g_trayHwnd          = nullptr;
static HINSTANCE      g_hInstance         = nullptr;
static WCHAR          g_windhawkPath[MAX_PATH] = {};
static WCHAR          g_ddoresDllPath[MAX_PATH] = {};  // full system32 path
static WCHAR          g_lastIconSetting[MAX_DEVICE_SLOTS][32] = {};
static HICON          g_hWindHawkIcon     = nullptr;
static HBITMAP        g_hWindHawkBmp      = nullptr;
static DWORD          g_lastClickTime     = 0;
static UINT           g_taskbarCreatedMsg = 0;

// Tray icon position (used by Raw Input scroll handler)
static RECT           g_trayIconRect      = {};

// Per-slot icon handles
static HICON          g_iconDev[MAX_DEVICE_SLOTS]     = {};
static HBITMAP        g_hIconDevBmp[MAX_DEVICE_SLOTS] = {};

// ── Shared state (protected by g_stateLock unless marked atomic) ─────────────
// Read by the worker thread (CycleAudioDevice) and tray thread (UpdateTrayTip,
// BuildAndShowContextMenu). Written by LoadDeviceSelections/LoadUserIconsAndSettings
// (main thread or tray thread via WM_RELOAD_ALL) and ToggleMuteCurrentDevice (tray thread).
// g_persistentMute is volatile LONG with Interlocked ops — not under g_stateLock.
static CRITICAL_SECTION g_stateLock;
static WCHAR  g_cachedDevId[MAX_DEVICE_SLOTS][512]  = {};
static WCHAR  g_cachedDevName[MAX_DEVICE_SLOTS][256] = {};
static int    g_deviceSlotCount = 2;
static bool   g_isMutedByUs     = false;
static WCHAR  g_mutedDeviceId[512] = {};
static std::vector<std::wstring> g_ownedMuteIds;  // successful mute changes this session
static LONG g_bindingGeneration = 0; // tray thread only
static WCHAR g_boundRenderId[512] = {};
static LONG   g_persistentMute = FALSE;  // re-apply mute after device cycles (use Interlocked ops)
static volatile LONG g_showVolumeBadge = FALSE;
// ─────────────────────────────────────────────────────────────────────────────

// Priority device list — up to MAX_DEVICE_SLOTS entries, index 0 = highest priority.
// Protected by g_stateLock (LoadPriorityList acquires it for writes).
static WCHAR  g_priorityDevIds[MAX_DEVICE_SLOTS][512] = {};
static int    g_priorityCount = 0;


// IMMNotificationClient registration
class AudioDeviceNotifier;
class VolNotifier;
static IMMDeviceEnumerator*  g_notifEnum      = nullptr;
static AudioDeviceNotifier*  g_deviceNotifier = nullptr;
static IAudioEndpointVolume*  g_pEndpointVol  = nullptr;  // tray-thread owned; current default endpoint
static VolNotifier*           g_pVolNotifier  = nullptr;  // registered on g_pEndpointVol

// Dashboard GUI thread — written only from the tray thread (BuildAndShowContextMenu)
// and read only from the main thread (WhTool_ModUninit), which runs after the
// tray thread has been waited for. No concurrent access → no lock needed.
static HANDLE        g_guiThread  = nullptr;
static volatile LONG g_guiRunning = 0;  // 1 while dashboard window is open
static volatile HWND g_dashboardHwnd = nullptr; // dashboard HWND, written/cleared on GUI thread

const CLSID CLSID_CPolicyConfigClient = {
    0x870af99c, 0x171d, 0x4f9e, {0xaf, 0x0d, 0xe6, 0x3d, 0xf4, 0x0c, 0x2b, 0xc9}
};
const IID IID_IPolicyConfig_Win10_11 = {
    0xf8679f50, 0x850a, 0x41cf, {0x9c, 0x72, 0x43, 0x0f, 0x29, 0x02, 0x90, 0xc8}
};

MIDL_INTERFACE("f8679f50-850a-41cf-9c72-430f290290c8")
IPolicyConfig : public IUnknown
{
public:
    virtual HRESULT STDMETHODCALLTYPE GetMixFormat(PCWSTR, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetDeviceFormat(PCWSTR, INT, void**) = 0;
    virtual HRESULT STDMETHODCALLTYPE ResetDeviceFormat(PCWSTR) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDeviceFormat(PCWSTR, void*, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetProcessingPeriod(PCWSTR, INT, PINT, PINT) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetProcessingPeriod(PCWSTR, PINT) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetShareMode(PCWSTR, void*) = 0;
    virtual HRESULT STDMETHODCALLTYPE GetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetPropertyValue(PCWSTR, const PROPERTYKEY&, PROPVARIANT*) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetDefaultEndpoint(PCWSTR wszDeviceId, ERole eRole) = 0;
    virtual HRESULT STDMETHODCALLTYPE SetEndpointVisibility(PCWSTR, INT) = 0;
};

// ─── Helpers ──────────────────────────────────────────────────────────────────

// ─── Colored dots ─────────────────────────────────────────────────────────────
// Each slot's tray icon is a colored dot. The slot's "icon" value holds a color
// key from kDotColors; for "custom" the "..._custom_path" value holds "#RRGGBB"
// (the same storage keys AudioSwap used for icon names and .ico paths).

struct DotColor { const WCHAR* key; const WCHAR* label; COLORREF color; };
static const DotColor kDotColors[] = {
    {L"blue",   L"Blue",            RGB(  0, 120, 215)},
    {L"green",  L"Green",           RGB( 16, 170,  80)},
    {L"orange", L"Orange",          RGB(247, 140,  20)},
    {L"purple", L"Purple",          RGB(150,  80, 220)},
    {L"red",    L"Red",             RGB(220,  40,  40)},
    {L"yellow", L"Yellow",          RGB(240, 200,  20)},
    {L"cyan",   L"Cyan",            RGB(  0, 190, 210)},
    {L"pink",   L"Pink",            RGB(235,  90, 170)},
    {L"white",  L"White",           RGB(240, 240, 240)},
    {L"gray",   L"Gray",            RGB(130, 130, 130)},
    {L"custom", L"Custom color...", RGB(130, 130, 130)},
};
static const int kDotColorCount = ARRAYSIZE(kDotColors);
static const COLORREF kDotFallback = RGB(130, 130, 130);

static bool IsDotKey(const WCHAR* key) {
    if (!key || !key[0]) return false;
    for (const auto& c : kDotColors)
        if (wcscmp(c.key, key) == 0) return true;
    return false;
}

// Default color of slot i (0-based): blue, green, orange, purple, red, yellow.
static const WCHAR* DefaultDotKey(int slot) {
    return kDotColors[(slot < 0 ? 0 : slot) % 6].key;
}

static bool ParseHexColor(const WCHAR* s, COLORREF* out) {
    if (!s || s[0] != L'#' || wcslen(s) != 7) return false;
    unsigned r = 0, g = 0, b = 0;
    if (swscanf_s(s + 1, L"%2x%2x%2x", &r, &g, &b) != 3) return false;
    *out = RGB(r, g, b);
    return true;
}

static void FormatHexColor(COLORREF c, WCHAR* buf, size_t cch) {
    swprintf_s(buf, cch, L"#%02X%02X%02X", GetRValue(c), GetGValue(c), GetBValue(c));
}

static COLORREF DotColorFor(const WCHAR* key, const WCHAR* custom) {
    if (key && wcscmp(key, L"custom") == 0) {
        COLORREF c;
        return ParseHexColor(custom, &c) ? c : kDotFallback;
    }
    for (const auto& c : kDotColors)
        if (key && wcscmp(c.key, key) == 0) return c.color;
    return kDotFallback;
}

// Anti-aliased filled dot with a slightly darker rim (so light colors stay
// visible on a light taskbar). Straight (non-premultiplied) alpha, as icons use.
static HICON CreateDotIcon(COLORREF color, int size = 32) {
    std::vector<DWORD> px(size * size, 0);
    std::vector<BYTE> maskBits(((size + 15) / 16) * 2 * size, 0xFF);  // 1 = transparent
    const int rowBytes = ((size + 15) / 16) * 2;
    const float c = size / 2.0f;
    const float rOuter = size * 0.44f;
    const float rInner = rOuter - std::max(1.25f, size / 22.0f);
    const BYTE r = GetRValue(color), g = GetGValue(color), b = GetBValue(color);
    const BYTE rr = (BYTE)(r * 0.6f), rg = (BYTE)(g * 0.6f), rb = (BYTE)(b * 0.6f);
    const int SS = 4;  // 4x4 supersampling
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            int nIn = 0, nRim = 0;
            for (int sy = 0; sy < SS; sy++) {
                for (int sx = 0; sx < SS; sx++) {
                    float fx = x + (sx + 0.5f) / SS - c, fy = y + (sy + 0.5f) / SS - c;
                    float d2 = fx * fx + fy * fy;
                    if (d2 <= rInner * rInner) nIn++;
                    else if (d2 <= rOuter * rOuter) nRim++;
                }
            }
            int n = nIn + nRim;
            if (!n) continue;
            BYTE a = (BYTE)(n * 255 / (SS * SS));
            BYTE pr = (BYTE)((r * nIn + rr * nRim) / n);
            BYTE pg = (BYTE)((g * nIn + rg * nRim) / n);
            BYTE pb = (BYTE)((b * nIn + rb * nRim) / n);
            px[y * size + x] = ((DWORD)a << 24) | ((DWORD)pr << 16) | ((DWORD)pg << 8) | pb;
            maskBits[y * rowBytes + x / 8] &= (BYTE)~(0x80 >> (x % 8));
        }
    }
    HDC screen = GetDC(nullptr);
    if (!screen) return nullptr;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP hColor = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, screen);
    HBITMAP hMask = CreateBitmap(size, size, 1, 1, maskBits.data());
    HICON icon = nullptr;
    if (hColor && hMask && bits) {
        memcpy(bits, px.data(), px.size() * sizeof(DWORD));
        ICONINFO ii = {};
        ii.fIcon = TRUE;
        ii.hbmColor = hColor;
        ii.hbmMask = hMask;
        icon = CreateIconIndirect(&ii);
    }
    if (hColor) DeleteObject(hColor);
    if (hMask) DeleteObject(hMask);
    return icon;
}

// ─── Settings dashboard ───────────────────────────────────────────────────────

namespace AudioSwapGui {

    // ── Palette ───────────────────────────────────────────────────────────────
    static const COLORREF kClrBg      = RGB(24, 24, 24);
    static const COLORREF kClrSurface = RGB(36, 36, 36);
    static const COLORREF kClrBorder  = RGB(56, 56, 56);
    static const COLORREF kClrText    = RGB(224, 224, 224);
    static const COLORREF kClrDim     = RGB(128, 128, 128);
    static const COLORREF kClrInput   = RGB(28, 28, 28);
    static const COLORREF kClrAccent  = RGB(0, 120, 212);
    static const COLORREF kClrAccentP = RGB(0,  96, 170);  // pressed
    static const COLORREF kClrDarkBtn = RGB(44, 44, 44);
    static const COLORREF kClrDarkBP  = RGB(32, 32, 32);   // pressed

    // ── Layout constants ──────────────────────────────────────────────────────
    static const int kSW       = 414;  // slots panel width (right)
    static const int kPW       = 220;  // priority panel width (left)
    static const int kGap      =  12;  // gap between panels
    static const int kCW       = kSW + kGap + kPW;  // total client width (646)
    static const int kTopH     =  72;  // height of global-settings section
    static const int kSlotH    =  76;  // height per slot row
    static const int kPrioRowH =  52;  // height per priority row (device + icon lines)
    static const int kIconSz   =  28;  // icon drawn size

    struct DeviceInfo { std::wstring id, name; };

    struct State {
        HWND hTrayHwnd = nullptr;
        HWND hMainWnd  = nullptr;

        HFONT  hFont      = nullptr;
        HBRUSH hBgBrush   = nullptr;   // kClrBg  — returned from WM_CTLCOLOR*
        HBRUSH hInpBrush  = nullptr;   // kClrInput
        HBRUSH hSurfBrush = nullptr;   // kClrSurface

        int deviceCount = 2;

        std::vector<DeviceInfo> activeDevices;

        struct Slot {
            HWND  hDevCombo    = nullptr;
            HWND  hIconCombo   = nullptr;
            HWND  hBrowseBtn   = nullptr;
            HICON hPreviewIcon = nullptr;
            std::wstring id, name, iconKey;
            WCHAR customPath[MAX_PATH] = {};
            bool isOffline = false;
        } slots[6];

        HWND hCountCombo = nullptr;
        HWND hSaveBtn    = nullptr;
        HWND hCancelBtn  = nullptr;
        HWND hKoFiBtn    = nullptr;
        HWND hPersistMuteBtn = nullptr;
        HWND hBadgeBtn = nullptr;

        UINT dpi = 96;
        bool advancedMode = false;

        // Priority section
        struct PrioSlot {
            HWND hDevCombo  = nullptr;
            HWND hIconCombo = nullptr;
            HWND hBrowseBtn = nullptr;
            std::wstring id, name, iconKey;
            WCHAR customPath[MAX_PATH] = {};
            bool isOffline = false;
        } prioSlots[MAX_DEVICE_SLOTS];
    };

    // The "icon" pickers now pick dot colors (see kDotColors).
    static const WCHAR* kIconKeys[] = {
        kDotColors[0].key, kDotColors[1].key, kDotColors[2].key, kDotColors[3].key,
        kDotColors[4].key, kDotColors[5].key, kDotColors[6].key, kDotColors[7].key,
        kDotColors[8].key, kDotColors[9].key, kDotColors[10].key
    };
    static const WCHAR* kIconLabels[] = {
        kDotColors[0].label, kDotColors[1].label, kDotColors[2].label, kDotColors[3].label,
        kDotColors[4].label, kDotColors[5].label, kDotColors[6].label, kDotColors[7].label,
        kDotColors[8].label, kDotColors[9].label, kDotColors[10].label
    };
    static const int kIconCount = 11;
    static_assert(kIconCount == kDotColorCount, "color list and picker out of sync");

    // Opens the Windows color dialog, starting at the current custom color.
    // On OK writes "#RRGGBB" into custom (the slot's customPath buffer).
    static bool PickDotColor(HWND owner, WCHAR* custom, size_t cch) {
        static COLORREF s_customColors[16] = {};
        COLORREF start = DotColorFor(L"custom", custom);
        CHOOSECOLORW cc = {};
        cc.lStructSize  = sizeof(cc);
        cc.hwndOwner    = owner;
        cc.rgbResult    = start;
        cc.lpCustColors = s_customColors;
        cc.Flags        = CC_RGBINIT | CC_FULLOPEN | CC_ANYCOLOR;
        if (!ChooseColorW(&cc)) return false;
        FormatHexColor(cc.rgbResult, custom, cch);
        return true;
    }

    // ── Helpers ───────────────────────────────────────────────────────────────

    // Scale a base-96-DPI pixel value to the current DPI.
    static int Sc(int px, UINT dpi) { return MulDiv(px, (int)dpi, 96); }

    // x-origin of the slots (right) panel.
    static int SlotsX(UINT dpi) { return Sc(kPW + kGap, dpi); }

    // y-coordinate of slot i's top edge in client space (slots panel).
    static int SlotY(int i, UINT dpi){ return Sc(kTopH,dpi) + i * Sc(kSlotH,dpi); }

    // y-coordinate of priority row i's top edge in client space (priority panel).
    static int PrioRowY(int i, UINT dpi){ return Sc(32,dpi) + i * Sc(kPrioRowH,dpi); }

    // Dot preview for a slot (32px). Caller owns the HICON.
    static HICON LoadSlotPreview(const std::wstring& key, const WCHAR* customPath) {
        return CreateDotIcon(DotColorFor(key.c_str(), customPath), 32);
    }

    static void RefreshPreview(State* s, int i) {
        if (s->slots[i].hPreviewIcon) { DestroyIcon(s->slots[i].hPreviewIcon); }
        s->slots[i].hPreviewIcon = LoadSlotPreview(s->slots[i].iconKey, s->slots[i].customPath);
    }

    // Apply DarkMode_CFD theme to a combo so its dropdown renders dark on Win10+.
    static void DarkCombo(HWND h) {
        HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
        if (!ux) ux = LoadLibraryExW(L"uxtheme.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (!ux) return;
        using Fn = HRESULT(WINAPI*)(HWND, LPCWSTR, LPCWSTR);
        auto fn = reinterpret_cast<Fn>(GetProcAddress(ux, "SetWindowTheme"));
        if (fn) fn(h, L"DarkMode_CFD", nullptr);
    }

    // Reposition all child controls and resize the window using the current DPI.
    static void LayoutControls(State* s) {
        if (!s->hMainWnd) return;
        UINT d = s->dpi;
        int sx = s->advancedMode ? SlotsX(d) : 0;

        // Top row (right panel)
        SetWindowPos(s->hCountCombo, nullptr, sx+Sc(80,d), Sc(18,d), Sc(62,d), Sc(200,d), SWP_NOZORDER|SWP_NOACTIVATE);

        // Slot controls (right panel)
        for (int i = 0; i < 6; i++) {
            int y = SlotY(i, d);
            SetWindowPos(s->slots[i].hDevCombo,  nullptr, sx+Sc(46,d), y+Sc(22,d), Sc(356,d), Sc(300,d), SWP_NOZORDER|SWP_NOACTIVATE);
            SetWindowPos(s->slots[i].hIconCombo, nullptr, sx+Sc(46,d), y+Sc(50,d), Sc(258,d), Sc(300,d), SWP_NOZORDER|SWP_NOACTIVATE);
            SetWindowPos(s->slots[i].hBrowseBtn, nullptr, sx+Sc(310,d), y+Sc(48,d), Sc(92,d), Sc(26,d), SWP_NOZORDER|SWP_NOACTIVATE);
        }

        // Priority controls (left panel)
        // x=50 leaves room for the "1st:" etc. rank label to the left of each device combo.
        for (int i = 0; i < MAX_DEVICE_SLOTS; i++) {
            int rowY = PrioRowY(i, d);
            bool showBrowse = s->advancedMode && (s->prioSlots[i].iconKey == L"custom");
            int iconW = showBrowse ? Sc(106,d) : Sc(158,d);
            SetWindowPos(s->prioSlots[i].hDevCombo,  nullptr, Sc(50,d),  rowY,          Sc(158,d), Sc(200,d), SWP_NOZORDER|SWP_NOACTIVATE);
            SetWindowPos(s->prioSlots[i].hIconCombo, nullptr, Sc(50,d),  rowY+Sc(26,d), iconW,     Sc(200,d), SWP_NOZORDER|SWP_NOACTIVATE);
            SetWindowPos(s->prioSlots[i].hBrowseBtn, nullptr, Sc(158,d), rowY+Sc(24,d), Sc(50,d),  Sc(24,d),  SWP_NOZORDER|SWP_NOACTIVATE);
        }

        // Button row (right panel, below visible slots)
        int btnY = SlotY(s->deviceCount, d) + Sc(8,d);
        SetWindowPos(s->hSaveBtn,   nullptr, sx+Sc(12,d),  btnY, Sc(148,d), Sc(28,d), SWP_NOZORDER|SWP_NOACTIVATE);
        SetWindowPos(s->hCancelBtn, nullptr, sx+Sc(168,d), btnY, Sc(88,d),  Sc(28,d), SWP_NOZORDER|SWP_NOACTIVATE);
        SetWindowPos(s->hKoFiBtn,   nullptr, sx+Sc(264,d), btnY, Sc(138,d), Sc(28,d), SWP_NOZORDER|SWP_NOACTIVATE);

        int chkY = btnY + Sc(28,d) + Sc(6,d);
        SetWindowPos(s->hPersistMuteBtn, nullptr, sx+Sc(12,d), chkY, Sc(180,d), Sc(22,d), SWP_NOZORDER|SWP_NOACTIVATE);
        SetWindowPos(s->hBadgeBtn, nullptr, sx+Sc(208,d), chkY, Sc(194,d), Sc(22,d), SWP_NOZORDER|SWP_NOACTIVATE);
        int prioPanelH = Sc(32,d) + MAX_DEVICE_SLOTS * Sc(kPrioRowH,d) + Sc(12,d);
        int slotsPanelH = chkY + Sc(22,d) + Sc(12,d);
        int clientH = prioPanelH > slotsPanelH ? prioPanelH : slotsPanelH;

        RECT rc = {0, 0, Sc(s->advancedMode ? kCW : kSW, d), clientH};
        AdjustWindowRectEx(&rc,
            WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
            FALSE, WS_EX_DLGMODALFRAME);
        RECT wr; GetWindowRect(s->hMainWnd, &wr);
        SetWindowPos(s->hMainWnd, nullptr, wr.left, wr.top,
                     rc.right - rc.left, rc.bottom - rc.top,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }

    static void UpdateSlotVisibility(State* s) {
        for (int i = 0; i < 6; i++) {
            bool vis = (i < s->deviceCount);
            ShowWindow(s->slots[i].hDevCombo,  vis ? SW_SHOW : SW_HIDE);
            ShowWindow(s->slots[i].hIconCombo, vis ? SW_SHOW : SW_HIDE);
            ShowWindow(s->slots[i].hBrowseBtn,
                       (vis && s->slots[i].iconKey == L"custom") ? SW_SHOW : SW_HIDE);
        }
        for (int i = 0; i < MAX_DEVICE_SLOTS; i++) {
            ShowWindow(s->prioSlots[i].hDevCombo,  s->advancedMode ? SW_SHOW : SW_HIDE);
            ShowWindow(s->prioSlots[i].hIconCombo, s->advancedMode ? SW_SHOW : SW_HIDE);
            ShowWindow(s->prioSlots[i].hBrowseBtn,
                       (s->advancedMode && s->prioSlots[i].iconKey == L"custom") ? SW_SHOW : SW_HIDE);
        }
        LayoutControls(s);
        if (s->hMainWnd) InvalidateRect(s->hMainWnd, nullptr, TRUE);
    }

    static BOOL CALLBACK ApplyFontProc(HWND child, LPARAM hf) {
        SendMessageW(child, WM_SETFONT, (WPARAM)hf, TRUE);
        return TRUE;
    }

    // ── State I/O ─────────────────────────────────────────────────────────────

    static void LoadState(State& s) {
        s.advancedMode = (Wh_GetIntSetting(L"advancedMode") != 0);

        IMMDeviceEnumerator* pEnum = nullptr;
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                       CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                       (void**)&pEnum))) {
            IMMDeviceCollection* pColl = nullptr;
            if (SUCCEEDED(pEnum->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &pColl))) {
                UINT count = 0; pColl->GetCount(&count);
                for (UINT i = 0; i < count; i++) {
                    IMMDevice* pDev = nullptr;
                    if (SUCCEEDED(pColl->Item(i, &pDev))) {
                        LPWSTR pId = nullptr;
                        if (SUCCEEDED(pDev->GetId(&pId))) {
                            IPropertyStore* pStore = nullptr;
                            if (SUCCEEDED(pDev->OpenPropertyStore(STGM_READ, &pStore))) {
                                PROPVARIANT v; PropVariantInit(&v);
                                if (SUCCEEDED(pStore->GetValue(PKEY_Device_FriendlyName, &v))
                                    && v.pwszVal)
                                    s.activeDevices.push_back({pId, v.pwszVal});
                                PropVariantClear(&v); pStore->Release();
                            }
                            CoTaskMemFree(pId);
                        }
                        pDev->Release();
                    }
                }
                pColl->Release();
            }
            pEnum->Release();
        }

        {
            WCHAR dcBuf[8] = {};
            Wh_GetStringValue(L"deviceCount", dcBuf, 8);
            int n = 0;
            for (const WCHAR* p = dcBuf; *p >= L'0' && *p <= L'9'; p++) n = n*10 + (*p-L'0');
            s.deviceCount = (n >= 2 && n <= 6) ? n : 2;
        }

        for (int i = 0; i < 6; i++) {
            WCHAR kId[32], kNm[32], kPth[32], buf[512];
            swprintf_s(kId,  L"Device%dId",         i+1);
            swprintf_s(kNm,  L"Device%dName",       i+1);
            swprintf_s(kPth, L"icon%d_custom_path", i+1);
            Wh_GetStringValue(kId,  buf, 512); s.slots[i].id   = buf;
            Wh_GetStringValue(kNm,  buf, 256); s.slots[i].name = buf;
            WCHAR kIco[16]; swprintf_s(kIco, L"icon%d", i+1);
            WCHAR ikBuf[32] = {};
            Wh_GetStringValue(kIco, ikBuf, 32);
            s.slots[i].iconKey = IsDotKey(ikBuf) ? ikBuf : DefaultDotKey(i);
            Wh_GetStringValue(kPth, s.slots[i].customPath, MAX_PATH);
            s.slots[i].hPreviewIcon = LoadSlotPreview(s.slots[i].iconKey, s.slots[i].customPath);
            s.slots[i].isOffline = false;
        }

        for (int i = 0; i < 6; i++) {
            if (!s.slots[i].id.empty()) {
                bool found = false;
                for (auto& dev : s.activeDevices) {
                    if (dev.id == s.slots[i].id) {
                        found = true;
                        s.slots[i].name = dev.name;
                        break;
                    }
                }
                if (!found && !s.slots[i].name.empty()) {
                    int matchCount = 0;
                    size_t matchIdx = 0;
                    for (size_t d = 0; d < s.activeDevices.size(); d++) {
                        if (s.activeDevices[d].name == s.slots[i].name) {
                            matchCount++;
                            matchIdx = d;
                        }
                    }
                    if (matchCount == 1) {
                        const auto& candId = s.activeDevices[matchIdx].id;
                        bool usedElsewhere = false;
                        for (int k = 0; k < MAX_DEVICE_SLOTS; k++) {
                            if (k != i && s.slots[k].id == candId) {
                                usedElsewhere = true;
                                break;
                            }
                        }
                        if (!usedElsewhere) {
                            found = true;
                            s.slots[i].id = candId;
                            s.slots[i].name = s.activeDevices[matchIdx].name;
                        }
                    }
                }
                if (!found) s.slots[i].isOffline = true;
            }
        }

        for (int i = 0; i < MAX_DEVICE_SLOTS; i++) {
            WCHAR kId[32], kNm[32], kIco[32], kPth[32], buf[512];
            swprintf_s(kId,  L"priority%d",                 i+1);
            swprintf_s(kNm,  L"priority%d_name",             i+1);
            swprintf_s(kIco, L"priority%d_icon",             i+1);
            swprintf_s(kPth, L"priority%d_icon_custom_path", i+1);
            Wh_GetStringValue(kId, buf, 512); s.prioSlots[i].id   = buf;
            Wh_GetStringValue(kNm, buf, 512); s.prioSlots[i].name = buf;
            WCHAR ikBuf[32] = {};
            Wh_GetStringValue(kIco, ikBuf, 32);
            s.prioSlots[i].iconKey = IsDotKey(ikBuf) ? ikBuf : DefaultDotKey(i);
            Wh_GetStringValue(kPth, s.prioSlots[i].customPath, MAX_PATH);
            s.prioSlots[i].isOffline = false;
            if (!s.prioSlots[i].id.empty()) {
                bool found = false;
                for (auto& dev : s.activeDevices)
                    if (dev.id == s.prioSlots[i].id) { found = true; break; }
                if (!found) s.prioSlots[i].isOffline = true;
            }
        }
    }

    // ── Window procedure ──────────────────────────────────────────────────────

    static LRESULT CALLBACK DashboardWndProc(HWND hWnd, UINT msg,
                                             WPARAM wParam, LPARAM lParam) {
        State* s = reinterpret_cast<State*>(GetWindowLongPtrW(hWnd, GWLP_USERDATA));

        switch (msg) {

        // ── Initialise ────────────────────────────────────────────────────────
        case WM_CREATE: {
            auto* cs = reinterpret_cast<CREATESTRUCTW*>(lParam);
            s = reinterpret_cast<State*>(cs->lpCreateParams);
            SetWindowLongPtrW(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(s));
            s->hMainWnd = hWnd;
            s->dpi      = GetDpiForWindow(hWnd);
            {
                LOGFONTW lf = {};
                lf.lfHeight  = -MulDiv(10, (int)s->dpi, 72);  // 10pt at current DPI
                lf.lfWeight  = FW_NORMAL;
                lf.lfQuality = CLEARTYPE_QUALITY;
                lf.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
                wcscpy_s(lf.lfFaceName, L"Segoe UI");
                s->hFont = CreateFontIndirectW(&lf);
            }
            s->hBgBrush   = CreateSolidBrush(kClrBg);
            s->hInpBrush  = CreateSolidBrush(kClrInput);
            s->hSurfBrush = CreateSolidBrush(kClrSurface);

            HINSTANCE hInst = GetModuleHandleW(nullptr);

            // ── Top row: Devices count + Interaction Mode ─────────────────────
            // All labels are painted in WM_PAINT; only combos are child HWNDs.
            // Layout (x): "Devices:" @12 → combo @80 w=62 → "Mode:" @156 → combo @198 w=204
            s->hCountCombo = CreateWindowExW(WS_EX_CLIENTEDGE, L"COMBOBOX", nullptr,
                WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST, 80, 18, 62, 200,
                hWnd, (HMENU)(UINT_PTR)100, hInst, nullptr);
            for (int i = 2; i <= 6; i++) {
                WCHAR b[4]; swprintf_s(b, L"%d", i);
                SendMessageW(s->hCountCombo, CB_ADDSTRING, 0, (LPARAM)b);
            }
            SendMessageW(s->hCountCombo, CB_SETCURSEL, s->deviceCount - 2, 0);
            DarkCombo(s->hCountCombo);

            // The swap-mode combo is gone: left-click always switches outputs.

            // ── Per-slot controls ─────────────────────────────────────────────
            // Controls are created at (0,0) and repositioned by LayoutControls below.
            for (int i = 0; i < 6; i++) {
                s->slots[i].hDevCombo = CreateWindowExW(WS_EX_CLIENTEDGE, L"COMBOBOX", nullptr,
                    WS_CHILD|CBS_DROPDOWNLIST, 0, 0, 10, 300,
                    hWnd, (HMENU)(UINT_PTR)(200+i), hInst, nullptr);
                int sel = -1;
                for (int j = 0; j < (int)s->activeDevices.size(); j++) {
                    int idx = (int)SendMessageW(s->slots[i].hDevCombo, CB_ADDSTRING,
                                                0, (LPARAM)s->activeDevices[j].name.c_str());
                    if (s->slots[i].id == s->activeDevices[j].id)
                        sel = idx;
                }
                if (s->slots[i].isOffline) {
                    const WCHAR* displayName = !s->slots[i].name.empty() ? s->slots[i].name.c_str() : L"Unknown Device";
                    WCHAR offLabel[320];
                    swprintf_s(offLabel, L"%s (Disconnected)", displayName);
                    int idx = (int)SendMessageW(s->slots[i].hDevCombo, CB_ADDSTRING,
                                                0, (LPARAM)offLabel);
                    sel = idx;
                }
                if (sel >= 0) SendMessageW(s->slots[i].hDevCombo, CB_SETCURSEL, sel, 0);
                DarkCombo(s->slots[i].hDevCombo);

                s->slots[i].hIconCombo = CreateWindowExW(WS_EX_CLIENTEDGE, L"COMBOBOX", nullptr,
                    WS_CHILD|CBS_DROPDOWNLIST, 0, 0, 10, 300,
                    hWnd, (HMENU)(UINT_PTR)(300+i), hInst, nullptr);
                int isel = 0;
                for (int j = 0; j < kIconCount; j++) {
                    SendMessageW(s->slots[i].hIconCombo, CB_ADDSTRING, 0, (LPARAM)kIconLabels[j]);
                    if (s->slots[i].iconKey == kIconKeys[j]) isel = j;
                }
                SendMessageW(s->slots[i].hIconCombo, CB_SETCURSEL, isel, 0);
                DarkCombo(s->slots[i].hIconCombo);

                s->slots[i].hBrowseBtn = CreateWindowExW(0, L"BUTTON", L"Pick...",
                    WS_CHILD|BS_OWNERDRAW, 0, 0, 10, 10,
                    hWnd, (HMENU)(UINT_PTR)(400+i), hInst, nullptr);
            }

            // ── Priority controls (left panel) ────────────────────────────────
            for (int i = 0; i < MAX_DEVICE_SLOTS; i++) {
                // Device combo (500+i)
                s->prioSlots[i].hDevCombo = CreateWindowExW(WS_EX_CLIENTEDGE, L"COMBOBOX", nullptr,
                    WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST, 0, 0, 10, 300,
                    hWnd, (HMENU)(UINT_PTR)(500+i), hInst, nullptr);
                SendMessageW(s->prioSlots[i].hDevCombo, CB_ADDSTRING, 0, (LPARAM)L"None");
                int psel = 0;
                for (int j = 0; j < (int)s->activeDevices.size(); j++) {
                    int idx = (int)SendMessageW(s->prioSlots[i].hDevCombo, CB_ADDSTRING,
                                                0, (LPARAM)s->activeDevices[j].name.c_str());
                    if (s->prioSlots[i].id == s->activeDevices[j].id) psel = idx;
                }
                if (s->prioSlots[i].isOffline) {
                    const WCHAR* displayName = !s->prioSlots[i].name.empty() ? s->prioSlots[i].name.c_str() : L"Unknown Device";
                    WCHAR offLabel[320];
                    swprintf_s(offLabel, L"%s (offline)", displayName);
                    int idx = (int)SendMessageW(s->prioSlots[i].hDevCombo, CB_ADDSTRING,
                                                0, (LPARAM)offLabel);
                    psel = idx;
                }
                SendMessageW(s->prioSlots[i].hDevCombo, CB_SETCURSEL, psel, 0);
                DarkCombo(s->prioSlots[i].hDevCombo);

                // Icon combo (600+i)
                s->prioSlots[i].hIconCombo = CreateWindowExW(WS_EX_CLIENTEDGE, L"COMBOBOX", nullptr,
                    WS_CHILD|WS_VISIBLE|CBS_DROPDOWNLIST, 0, 0, 10, 300,
                    hWnd, (HMENU)(UINT_PTR)(600+i), hInst, nullptr);
                int isel = 0;
                for (int j = 0; j < kIconCount; j++) {
                    SendMessageW(s->prioSlots[i].hIconCombo, CB_ADDSTRING, 0, (LPARAM)kIconLabels[j]);
                    if (s->prioSlots[i].iconKey == kIconKeys[j]) isel = j;
                }
                SendMessageW(s->prioSlots[i].hIconCombo, CB_SETCURSEL, isel, 0);
                DarkCombo(s->prioSlots[i].hIconCombo);

                // Browse button (700+i) — visible only when iconKey == "custom"
                s->prioSlots[i].hBrowseBtn = CreateWindowExW(0, L"BUTTON", L"Pick...",
                    WS_CHILD|BS_OWNERDRAW|(s->prioSlots[i].iconKey == L"custom" ? WS_VISIBLE : 0),
                    0, 0, 10, 10,
                    hWnd, (HMENU)(UINT_PTR)(700+i), hInst, nullptr);
            }

            // ── Bottom buttons ────────────────────────────────────────────────
            s->hSaveBtn = CreateWindowExW(0, L"BUTTON", L"Save and Apply",
                WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, 0, 0, 10, 10,
                hWnd, (HMENU)IDOK, hInst, nullptr);
            s->hCancelBtn = CreateWindowExW(0, L"BUTTON", L"Cancel",
                WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, 0, 0, 10, 10,
                hWnd, (HMENU)IDCANCEL, hInst, nullptr);
            s->hKoFiBtn = CreateWindowExW(0, L"BUTTON", L"Buy Me Coffee",
                WS_CHILD|WS_VISIBLE|BS_OWNERDRAW, 0, 0, 10, 10,
                hWnd, (HMENU)IDC_BTN_KOFI, hInst, nullptr);

            s->hPersistMuteBtn = CreateWindowExW(0, L"BUTTON", L"Persistent Mute",
                WS_CHILD|WS_VISIBLE|BS_AUTOCHECKBOX, 0, 0, 10, 10,
                hWnd, (HMENU)IDC_PERSISTENT_MUTE, hInst, nullptr);
            s->hBadgeBtn = CreateWindowExW(0, L"BUTTON", L"Show volume badge",
                WS_CHILD|WS_VISIBLE|BS_AUTOCHECKBOX, 0, 0, 10, 10,
                hWnd, (HMENU)IDC_SHOW_VOLUME_BADGE, hInst, nullptr);
            {
                HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
                if (ux) {
                    using Fn = HRESULT(WINAPI*)(HWND, LPCWSTR, LPCWSTR);
                    auto fn = (Fn)GetProcAddress(ux, "SetWindowTheme");
                    if (fn) {
                        fn(s->hPersistMuteBtn, L"", L"");
                        fn(s->hBadgeBtn, L"", L"");
                    }
                }
            }
            if (InterlockedOr(&g_persistentMute, 0))
                SendMessageW(s->hPersistMuteBtn, BM_SETCHECK, BST_CHECKED, 0);
            if (InterlockedOr(&g_showVolumeBadge, 0))
                SendMessageW(s->hBadgeBtn, BM_SETCHECK, BST_CHECKED, 0);


            EnumChildWindows(hWnd, ApplyFontProc, reinterpret_cast<LPARAM>(s->hFont));
            UpdateSlotVisibility(s);  // also calls LayoutControls → positions everything

            // Request dark title bar from DWM (Win10 1903+, silently fails earlier)
            {
                HMODULE dwm = GetModuleHandleW(L"dwmapi.dll");
                if (!dwm) dwm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
                if (dwm) {
                    using DwmFn = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
                    auto fn = reinterpret_cast<DwmFn>(GetProcAddress(dwm, "DwmSetWindowAttribute"));
                    if (fn) { BOOL dark = TRUE; fn(hWnd, 20, &dark, sizeof(dark)); }
                }
            }
            return 0;
        }

        // ── Background & painting ─────────────────────────────────────────────
        case WM_ERASEBKGND: {
            RECT rc; GetClientRect(hWnd, &rc);
            FillRect((HDC)wParam, &rc, s ? s->hBgBrush : (HBRUSH)GetStockObject(BLACK_BRUSH));
            return 1;
        }

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            HFONT hOldFont = (HFONT)SelectObject(hdc, s->hFont);
            SetBkMode(hdc, TRANSPARENT);
            RECT cr; GetClientRect(hWnd, &cr);
            UINT d = s->dpi;
            int sx = s->advancedMode ? SlotsX(d) : 0;

            if (s->advancedMode) {
                // ── Left panel background + vertical separator ────────────────
                {
                    RECT lp = {0, 0, Sc(kPW,d), cr.bottom};
                    FillRect(hdc, &lp, s->hSurfBrush);
                    HPEN p = CreatePen(PS_SOLID, 1, kClrBorder);
                    HPEN op = (HPEN)SelectObject(hdc, p);
                    MoveToEx(hdc, Sc(kPW,d), 0, nullptr);
                    LineTo(hdc, Sc(kPW,d), cr.bottom);
                    SelectObject(hdc, op); DeleteObject(p);
                }

                // ── Left panel: Device Priority header + rank labels ──────────
                static const WCHAR* kRankLabels[] = {L"1st:", L"2nd:", L"3rd:", L"4th:", L"5th:", L"6th:"};
                SetTextColor(hdc, kClrText);
                {
                    RECT r2 = {Sc(12,d), Sc(10,d), Sc(kPW-4,d), Sc(28,d)};
                    DrawTextW(hdc, L"Device Priority", -1, &r2, DT_LEFT|DT_TOP);
                }
                SetTextColor(hdc, kClrDim);
                for (int i = 0; i < MAX_DEVICE_SLOTS; i++) {
                    int rowY = PrioRowY(i, d);
                    RECT rk = {Sc(12,d), rowY + Sc(3,d),  Sc(48,d), rowY + Sc(19,d)};
                    RECT ri = {Sc(12,d), rowY + Sc(29,d), Sc(48,d), rowY + Sc(45,d)};
                    DrawTextW(hdc, kRankLabels[i], -1, &rk, DT_LEFT|DT_TOP);
                    DrawTextW(hdc, L"color:",       -1, &ri, DT_LEFT|DT_TOP);
                }
            }

            // ── Right panel: top-section labels ───────────────────────────────
            SetTextColor(hdc, kClrDim);
            RECT r;
            r = {sx+Sc(12,d), Sc(22,d), sx+Sc(78,d), Sc(38,d)};
            DrawTextW(hdc, L"Devices:", -1, &r, DT_LEFT|DT_TOP);
            // (No "Mode:" label: Scroll to Swap was removed, click to swap is the only mode.)

            // Separator between top controls and slot section
            {
                HPEN p = CreatePen(PS_SOLID, 1, kClrBorder);
                HPEN op = (HPEN)SelectObject(hdc, p);
                MoveToEx(hdc, sx+Sc(12,d), Sc(kTopH,d) - Sc(6,d), nullptr);
                LineTo(hdc, cr.right - Sc(12,d), Sc(kTopH,d) - Sc(6,d));
                SelectObject(hdc, op); DeleteObject(p);
            }

            // ── Per-slot headers, icons, and row labels ───────────────────────
            for (int i = 0; i < s->deviceCount; i++) {
                int y = SlotY(i, d);

                RECT hdr = {sx, y, cr.right, y + Sc(20,d)};
                FillRect(hdc, &hdr, s->hSurfBrush);

                SetTextColor(hdc, kClrDim);
                RECT sl = {sx+Sc(12,d), y + Sc(2,d), sx+Sc(100,d), y + Sc(18,d)};
                WCHAR lbl[16]; swprintf_s(lbl, L"Slot %d", i + 1);
                DrawTextW(hdc, lbl, -1, &sl, DT_LEFT|DT_TOP);

                if (s->slots[i].hPreviewIcon)
                    DrawIconEx(hdc, sx+Sc(12,d), y + Sc(22,d), s->slots[i].hPreviewIcon,
                               Sc(kIconSz,d), Sc(kIconSz,d), 0, nullptr, DI_NORMAL);

                SetTextColor(hdc, kClrDim);
                RECT il = {sx+Sc(12,d), y + Sc(54,d), sx+Sc(44,d), y + Sc(68,d)};
                DrawTextW(hdc, L"Color:", -1, &il, DT_LEFT|DT_TOP);

                if (i < s->deviceCount - 1) {
                    HPEN p = CreatePen(PS_SOLID, 1, kClrBorder);
                    HPEN op = (HPEN)SelectObject(hdc, p);
                    MoveToEx(hdc, sx, y + Sc(kSlotH,d) - 1, nullptr);
                    LineTo(hdc, cr.right, y + Sc(kSlotH,d) - 1);
                    SelectObject(hdc, op); DeleteObject(p);
                }
            }

            SelectObject(hdc, hOldFont);
            EndPaint(hWnd, &ps);
            return 0;
        }

        // ── Dark theming for child controls ───────────────────────────────────
        case WM_CTLCOLORSTATIC:
            if (s) {
                SetTextColor((HDC)wParam, ((HWND)lParam == s->hPersistMuteBtn || (HWND)lParam == s->hBadgeBtn) ? kClrText : kClrDim);
                SetBkColor((HDC)wParam, kClrBg);
                return (LRESULT)s->hBgBrush;
            }
            break;
        case WM_CTLCOLOREDIT:
        case WM_CTLCOLORLISTBOX:
            if (s) {
                SetTextColor((HDC)wParam, kClrText);
                SetBkColor((HDC)wParam, kClrInput);
                return (LRESULT)s->hInpBrush;
            }
            break;
        case WM_CTLCOLORBTN:
            if (s) {
                if ((HWND)lParam == s->hPersistMuteBtn || (HWND)lParam == s->hBadgeBtn) {
                    SetTextColor((HDC)wParam, kClrText);
                    SetBkColor((HDC)wParam, kClrBg);
                }
                return (LRESULT)s->hBgBrush;
            }
            break;

        // ── Owner-draw buttons ────────────────────────────────────────────────
        case WM_DRAWITEM: {
            auto* dis = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
            if (dis->CtlType != ODT_BUTTON || !s) break;
            bool pressed = (dis->itemState & ODS_SELECTED) != 0;
            bool isSave  = (dis->CtlID == IDOK);
            bool isBrowse= (dis->CtlID >= 400 && dis->CtlID < 406) ||
                           (dis->CtlID >= 700 && dis->CtlID < 706);

            COLORREF bg;
            if      (isSave)   bg = pressed ? kClrAccentP : kClrAccent;
            else if (isBrowse) bg = pressed ? kClrDarkBP  : kClrSurface;
            else               bg = pressed ? kClrDarkBP  : kClrDarkBtn;

            HBRUSH hFill = CreateSolidBrush(bg);
            FillRect(dis->hDC, &dis->rcItem, hFill);
            DeleteObject(hFill);

            // 1px border
            HPEN hPen = CreatePen(PS_SOLID, 1,
                isSave ? kClrAccentP : kClrBorder);
            HPEN hOp  = (HPEN)SelectObject(dis->hDC, hPen);
            SelectObject(dis->hDC, GetStockObject(NULL_BRUSH));
            Rectangle(dis->hDC, dis->rcItem.left, dis->rcItem.top,
                                 dis->rcItem.right, dis->rcItem.bottom);
            SelectObject(dis->hDC, hOp); DeleteObject(hPen);

            // Button label
            WCHAR txt[64] = {}; GetWindowTextW(dis->hwndItem, txt, 64);
            SetTextColor(dis->hDC, kClrText);
            SetBkMode(dis->hDC, TRANSPARENT);
            HFONT hOldFont = (HFONT)SelectObject(dis->hDC, s->hFont);
            DrawTextW(dis->hDC, txt, -1, &dis->rcItem,
                      DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            SelectObject(dis->hDC, hOldFont);

            if (dis->itemState & ODS_FOCUS) DrawFocusRect(dis->hDC, &dis->rcItem);
            return TRUE;
        }

        // ── User interaction ──────────────────────────────────────────────────
        case WM_COMMAND: {
            int id = LOWORD(wParam);

            if (id == 100 && HIWORD(wParam) == CBN_SELCHANGE) {
                // Device count changed — resize window and show/hide slot rows
                s->deviceCount = (int)SendMessageW(s->hCountCombo, CB_GETCURSEL, 0, 0) + 2;
                UpdateSlotVisibility(s);  // calls LayoutControls internally

            } else if (id >= 300 && id < 306 && HIWORD(wParam) == CBN_SELCHANGE) {
                // Icon style changed for slot (id-300) — live preview update
                int slot = id - 300;
                int sel  = (int)SendMessageW(s->slots[slot].hIconCombo, CB_GETCURSEL, 0, 0);
                if (sel >= 0 && sel < kIconCount) s->slots[slot].iconKey = kIconKeys[sel];
                // First time "Custom color..." is chosen: open the color dialog right away.
                if (s->slots[slot].iconKey == L"custom" && !s->slots[slot].customPath[0])
                    PickDotColor(hWnd, s->slots[slot].customPath, ARRAYSIZE(s->slots[slot].customPath));
                RefreshPreview(s, slot);
                UINT d = s->dpi;
                int sx = s->advancedMode ? SlotsX(d) : 0;
                int y = SlotY(slot, d);
                RECT ir = {sx+Sc(12,d), y+Sc(20,d), sx+Sc(12,d)+Sc(kIconSz,d)+2, y+Sc(20,d)+Sc(kIconSz,d)+2};
                InvalidateRect(hWnd, &ir, TRUE);
                UpdateSlotVisibility(s);  // toggles Browse button

            } else if (id >= 400 && id < 406) {
                // Pick a custom dot color
                int slot = id - 400;
                if (PickDotColor(hWnd, s->slots[slot].customPath, ARRAYSIZE(s->slots[slot].customPath))) {
                    RefreshPreview(s, slot);
                    UINT d = s->dpi;
                    int sx = s->advancedMode ? SlotsX(d) : 0;
                    int y = SlotY(slot, d);
                    RECT ir = {sx+Sc(12,d), y+Sc(20,d), sx+Sc(12,d)+Sc(kIconSz,d)+2, y+Sc(20,d)+Sc(kIconSz,d)+2};
                    InvalidateRect(hWnd, &ir, TRUE);
                }

            } else if (id >= 600 && id < 606 && HIWORD(wParam) == CBN_SELCHANGE) {
                // Priority icon changed
                int slot = id - 600;
                int sel  = (int)SendMessageW(s->prioSlots[slot].hIconCombo, CB_GETCURSEL, 0, 0);
                if (sel >= 0 && sel < kIconCount) s->prioSlots[slot].iconKey = kIconKeys[sel];
                if (s->prioSlots[slot].iconKey == L"custom" && !s->prioSlots[slot].customPath[0])
                    PickDotColor(hWnd, s->prioSlots[slot].customPath, ARRAYSIZE(s->prioSlots[slot].customPath));
                ShowWindow(s->prioSlots[slot].hBrowseBtn,
                           s->prioSlots[slot].iconKey == L"custom" ? SW_SHOW : SW_HIDE);
                LayoutControls(s);

            } else if (id >= 700 && id < 706) {
                // Pick a custom dot color for a priority entry
                int slot = id - 700;
                PickDotColor(hWnd, s->prioSlots[slot].customPath, ARRAYSIZE(s->prioSlots[slot].customPath));

            } else if (id == IDOK) {
                s->deviceCount = (int)SendMessageW(s->hCountCombo, CB_GETCURSEL, 0, 0) + 2;
                for (int i = 0; i < 6; i++) {
                    int ds = (int)SendMessageW(s->slots[i].hDevCombo, CB_GETCURSEL, 0, 0);
                    if (ds >= 0 && ds < (int)s->activeDevices.size()) {
                        s->slots[i].id   = s->activeDevices[ds].id;
                        s->slots[i].name = s->activeDevices[ds].name;
                    }
                    int is = (int)SendMessageW(s->slots[i].hIconCombo, CB_GETCURSEL, 0, 0);
                    if (is >= 0 && is < kIconCount) s->slots[i].iconKey = kIconKeys[is];
                }
                WCHAR num[4]; swprintf_s(num, L"%d", s->deviceCount);
                Wh_SetStringValue(L"deviceCount", num);
                for (int i = 0; i < 6; i++) {
                    WCHAR kId[32], kNm[32], kIco[32], kPth[32];
                    swprintf_s(kId,  L"Device%dId",         i+1);
                    swprintf_s(kNm,  L"Device%dName",       i+1);
                    swprintf_s(kIco, L"icon%d",             i+1);
                    swprintf_s(kPth, L"icon%d_custom_path", i+1);
                    Wh_SetStringValue(kId,  s->slots[i].id.c_str());
                    Wh_SetStringValue(kNm,  s->slots[i].name.c_str());
                    Wh_SetStringValue(kIco, s->slots[i].iconKey.c_str());
                    Wh_SetStringValue(kPth, s->slots[i].customPath);
                }
                // Save priority list
                for (int i = 0; i < MAX_DEVICE_SLOTS; i++) {
                    WCHAR kId[32], kNm[32], kIco[32], kPth[32];
                    swprintf_s(kId,  L"priority%d",                 i+1);
                    swprintf_s(kNm,  L"priority%d_name",             i+1);
                    swprintf_s(kIco, L"priority%d_icon",             i+1);
                    swprintf_s(kPth, L"priority%d_icon_custom_path", i+1);
                    int psel = (int)SendMessageW(s->prioSlots[i].hDevCombo, CB_GETCURSEL, 0, 0);
                    if (psel == 0) {
                        Wh_SetStringValue(kId, L""); Wh_SetStringValue(kNm, L"");
                    } else if (psel - 1 < (int)s->activeDevices.size()) {
                        Wh_SetStringValue(kId, s->activeDevices[psel-1].id.c_str());
                        Wh_SetStringValue(kNm, s->activeDevices[psel-1].name.c_str());
                    } else {
                        // offline entry selected — preserve saved ID/name
                        Wh_SetStringValue(kId, s->prioSlots[i].id.c_str());
                        Wh_SetStringValue(kNm, s->prioSlots[i].name.c_str());
                    }
                    int pisel = (int)SendMessageW(s->prioSlots[i].hIconCombo, CB_GETCURSEL, 0, 0);
                    if (pisel >= 0 && pisel < kIconCount) {
                        Wh_SetStringValue(kIco, kIconKeys[pisel]);
                        s->prioSlots[i].iconKey = kIconKeys[pisel];
                    }
                    Wh_SetStringValue(kPth, s->prioSlots[i].customPath);
                }
                BOOL pmChecked = SendMessageW(s->hPersistMuteBtn, BM_GETCHECK, 0, 0);
                Wh_SetStringValue(L"persistentMute", pmChecked ? L"1" : L"0");
                BOOL badgeChecked = SendMessageW(s->hBadgeBtn, BM_GETCHECK, 0, 0);
                Wh_SetStringValue(L"showVolumeBadge", badgeChecked ? L"1" : L"0");

                if (s->hTrayHwnd) PostMessageW(s->hTrayHwnd, WM_RELOAD_ALL, 0, 0);
                DestroyWindow(hWnd);

            } else if (id == IDCANCEL) {
                DestroyWindow(hWnd);
            } else if (id == IDC_BTN_KOFI) {
                ShellExecuteW(nullptr, L"open", L"https://ko-fi.com/blackpaw21",
                              nullptr, nullptr, SW_SHOWNORMAL);
            }
            return 0;
        }

        // ── DPI change ────────────────────────────────────────────────────────
        case WM_DPICHANGED: {
            s->dpi = HIWORD(wParam);
            // Rebuild font at new DPI.
            DeleteObject(s->hFont);
            LOGFONTW lf = {};
            lf.lfHeight  = -MulDiv(10, (int)s->dpi, 72);
            lf.lfWeight  = FW_NORMAL;
            lf.lfQuality = CLEARTYPE_QUALITY;
            lf.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
            wcscpy_s(lf.lfFaceName, L"Segoe UI");
            s->hFont = CreateFontIndirectW(&lf);
            EnumChildWindows(hWnd, ApplyFontProc, (LPARAM)s->hFont);
            // Move to OS-suggested rect (avoids visual jump on DPI boundary crossing).
            const RECT* prc = reinterpret_cast<const RECT*>(lParam);
            SetWindowPos(hWnd, nullptr, prc->left, prc->top,
                         prc->right - prc->left, prc->bottom - prc->top,
                         SWP_NOZORDER | SWP_NOACTIVATE);
            LayoutControls(s);
            InvalidateRect(hWnd, nullptr, TRUE);
            return 0;
        }

        // ── Live device refresh (forwarded from IMMNotificationClient) ─────────
        case WM_REFRESH_DEVICE_LIST: {
            if (!s) break;
            // Save current selections (index into the old device list)
            std::vector<int> savedSlotSel(6, -1);
            std::vector<int> savedPrioSel(MAX_DEVICE_SLOTS, -1);
            for (int i = 0; i < 6; i++)
                savedSlotSel[i] = (int)SendMessageW(s->slots[i].hDevCombo, CB_GETCURSEL, 0, 0);
            for (int i = 0; i < MAX_DEVICE_SLOTS; i++)
                savedPrioSel[i] = (int)SendMessageW(s->prioSlots[i].hDevCombo, CB_GETCURSEL, 0, 0);
            auto oldDevices = std::move(s->activeDevices);

            // Re-enumerate active render devices
            IMMDeviceEnumerator* pEnum = nullptr;
            if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr,
                                           CLSCTX_ALL, __uuidof(IMMDeviceEnumerator),
                                           (void**)&pEnum))) {
                IMMDeviceCollection* pColl = nullptr;
                if (SUCCEEDED(pEnum->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &pColl))) {
                    UINT count = 0; pColl->GetCount(&count);
                    for (UINT i = 0; i < count; i++) {
                        IMMDevice* pDev = nullptr;
                        if (SUCCEEDED(pColl->Item(i, &pDev))) {
                            LPWSTR pId = nullptr;
                            if (SUCCEEDED(pDev->GetId(&pId))) {
                                IPropertyStore* pStore = nullptr;
                                if (SUCCEEDED(pDev->OpenPropertyStore(STGM_READ, &pStore))) {
                                    PROPVARIANT v; PropVariantInit(&v);
                                    if (SUCCEEDED(pStore->GetValue(PKEY_Device_FriendlyName, &v)) && v.pwszVal)
                                        s->activeDevices.push_back({pId, v.pwszVal});
                                    PropVariantClear(&v); pStore->Release();
                                }
                                CoTaskMemFree(pId);
                            }
                            pDev->Release();
                        }
                    }
                    pColl->Release();
                }
                pEnum->Release();
            }

            // Repopulate slot device combos
            for (int i = 0; i < 6; i++) {
                int oldSel = savedSlotSel[i];
                if (oldSel >= 0 && oldSel < (int)oldDevices.size()) {
                    s->slots[i].id   = oldDevices[oldSel].id;
                    s->slots[i].name = oldDevices[oldSel].name;
                }
            }

            for (int i = 0; i < 6; i++) {
                bool found = false;
                int foundIdx = -1;
                if (!s->slots[i].id.empty()) {
                    for (size_t j = 0; j < s->activeDevices.size(); j++) {
                        if (s->activeDevices[j].id == s->slots[i].id) {
                            found = true;
                            foundIdx = (int)j;
                            s->slots[i].name = s->activeDevices[j].name;
                            break;
                        }
                    }
                    if (!found && !s->slots[i].name.empty()) {
                        int matchCount = 0;
                        size_t matchIdx = 0;
                        for (size_t d = 0; d < s->activeDevices.size(); d++) {
                            if (s->activeDevices[d].name == s->slots[i].name) {
                                matchCount++;
                                matchIdx = d;
                            }
                        }
                        if (matchCount == 1) {
                            const auto& candId = s->activeDevices[matchIdx].id;
                            bool usedElsewhere = false;
                            for (int k = 0; k < 6; k++) {
                                if (k != i && s->slots[k].id == candId) {
                                    usedElsewhere = true;
                                    break;
                                }
                            }
                            if (!usedElsewhere) {
                                found = true;
                                foundIdx = (int)matchIdx;
                                s->slots[i].id = candId;
                                s->slots[i].name = s->activeDevices[matchIdx].name;
                            }
                        }
                    }
                }
                s->slots[i].isOffline = !found && !s->slots[i].id.empty();

                SendMessageW(s->slots[i].hDevCombo, CB_RESETCONTENT, 0, 0);
                int newSel = -1;
                for (int j = 0; j < (int)s->activeDevices.size(); j++) {
                    int idx = (int)SendMessageW(s->slots[i].hDevCombo, CB_ADDSTRING, 0,
                                                (LPARAM)s->activeDevices[j].name.c_str());
                    if (found && j == foundIdx) newSel = idx;
                }
                if (s->slots[i].isOffline) {
                    const WCHAR* displayName = !s->slots[i].name.empty() ? s->slots[i].name.c_str() : L"Unknown Device";
                    WCHAR offLabel[320];
                    swprintf_s(offLabel, L"%s (Disconnected)", displayName);
                    int idx = (int)SendMessageW(s->slots[i].hDevCombo, CB_ADDSTRING, 0,
                                                (LPARAM)offLabel);
                    newSel = idx;
                }
                if (newSel >= 0) {
                    SendMessageW(s->slots[i].hDevCombo, CB_SETCURSEL, newSel, 0);
                    InvalidateRect(s->slots[i].hDevCombo, nullptr, TRUE);
                }
            }

            // Repopulate priority device combos (index 0 = "None")
            for (int i = 0; i < MAX_DEVICE_SLOTS; i++) {
                int oldSel = savedPrioSel[i];
                if (oldSel == 0) {
                    s->prioSlots[i].id.clear();
                    s->prioSlots[i].name.clear();
                    s->prioSlots[i].isOffline = false;
                } else if (oldSel > 0 && (oldSel - 1) < (int)oldDevices.size()) {
                    s->prioSlots[i].id   = oldDevices[oldSel - 1].id;
                    s->prioSlots[i].name = oldDevices[oldSel - 1].name;
                }

                bool prioFound = false;
                int prioFoundIdx = -1;
                if (!s->prioSlots[i].id.empty()) {
                    for (size_t j = 0; j < s->activeDevices.size(); j++) {
                        if (s->activeDevices[j].id == s->prioSlots[i].id) {
                            prioFound = true;
                            prioFoundIdx = (int)j;
                            s->prioSlots[i].name = s->activeDevices[j].name;
                            break;
                        }
                    }
                }
                s->prioSlots[i].isOffline = !prioFound && !s->prioSlots[i].id.empty();

                SendMessageW(s->prioSlots[i].hDevCombo, CB_RESETCONTENT, 0, 0);
                SendMessageW(s->prioSlots[i].hDevCombo, CB_ADDSTRING, 0, (LPARAM)L"None");
                int newSel = 0; // default "None"
                for (int j = 0; j < (int)s->activeDevices.size(); j++) {
                    int idx = (int)SendMessageW(s->prioSlots[i].hDevCombo, CB_ADDSTRING, 0,
                                                (LPARAM)s->activeDevices[j].name.c_str());
                    if (prioFound && j == prioFoundIdx) newSel = idx;
                }
                if (s->prioSlots[i].isOffline) {
                    const WCHAR* displayName = !s->prioSlots[i].name.empty() ? s->prioSlots[i].name.c_str() : L"Unknown Device";
                    WCHAR offLabel[320];
                    swprintf_s(offLabel, L"%s (offline)", displayName);
                    int idx = (int)SendMessageW(s->prioSlots[i].hDevCombo, CB_ADDSTRING, 0,
                                                (LPARAM)offLabel);
                    newSel = idx;
                }
                SendMessageW(s->prioSlots[i].hDevCombo, CB_SETCURSEL, newSel, 0);
                InvalidateRect(s->prioSlots[i].hDevCombo, nullptr, TRUE);
            }
            return 0;
        }

        case WM_ACTIVATE_DASHBOARD:
            if (IsIconic(hWnd)) ShowWindow(hWnd, SW_RESTORE);
            SetForegroundWindow(hWnd);
            return 0;

        // ── Cleanup ───────────────────────────────────────────────────────────
        case WM_DESTROY:
            InterlockedExchangePointer((volatile PVOID*)&g_dashboardHwnd, nullptr);
            if (s) {
                DeleteObject(s->hFont);     s->hFont     = nullptr;
                DeleteObject(s->hBgBrush);  s->hBgBrush  = nullptr;
                DeleteObject(s->hInpBrush); s->hInpBrush = nullptr;
                DeleteObject(s->hSurfBrush);s->hSurfBrush= nullptr;
                for (int i = 0; i < 6; i++) {
                    if (s->slots[i].hPreviewIcon) {
                        DestroyIcon(s->slots[i].hPreviewIcon);
                        s->slots[i].hPreviewIcon = nullptr;
                    }
                }
            }
            PostQuitMessage(0);
            return 0;
        }
        return DefWindowProcW(hWnd, msg, wParam, lParam);
    }

    // ── GUI thread ────────────────────────────────────────────────────────────

    static DWORD WINAPI GuiThreadProc(LPVOID lpParam) {
        HRESULT hrCo = CoInitialize(nullptr);
        if (FAILED(hrCo) && hrCo != RPC_E_CHANGED_MODE) {
            Wh_Log(L"GuiThreadProc: CoInitialize failed (0x%X)", hrCo);
            return 1;
        }

        // Set Per-Monitor DPI Awareness V2 so Windows doesn't bitmap-scale the window.
        using SetTDACFn = DPI_AWARENESS_CONTEXT(WINAPI*)(DPI_AWARENESS_CONTEXT);
        if (auto fn = (SetTDACFn)GetProcAddress(
                GetModuleHandleW(L"user32.dll"), "SetThreadDpiAwarenessContext"))
            fn(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

        static const WCHAR kClass[] = L"AudioSwapDashboard";
        HINSTANCE hInst = GetModuleHandleW(nullptr);

        WNDCLASSEXW wc   = {sizeof(wc)};
        wc.lpfnWndProc   = DashboardWndProc;
        wc.hInstance     = hInst;
        wc.hCursor       = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = nullptr;  // WM_ERASEBKGND fills background
        wc.lpszClassName = kClass;
        RegisterClassExW(&wc);

        State state;
        state.hTrayHwnd = reinterpret_cast<HWND>(lpParam);
        LoadState(state);

        // Create at center of primary monitor (LayoutControls resizes in WM_CREATE
        // before ShowWindow, so the initial size is just a placeholder).
        int cxScr = GetSystemMetrics(SM_CXSCREEN);
        int cyScr = GetSystemMetrics(SM_CYSCREEN);
        int sx = cxScr / 4;
        int sy = cyScr / 4;

        HWND hWnd = CreateWindowExW(
            WS_EX_DLGMODALFRAME,
            kClass, L"AudioSwap Plus (Color Dots) Settings",
            WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
            sx, sy, cxScr / 2, cyScr / 2,
            nullptr, nullptr, hInst, &state);

        if (hWnd) {
            InterlockedExchangePointer((volatile PVOID*)&g_dashboardHwnd, hWnd);
            ShowWindow(hWnd, SW_SHOW);
            UpdateWindow(hWnd);
            MSG msg;
            while (GetMessageW(&msg, nullptr, 0, 0)) {
                if (!IsDialogMessageW(hWnd, &msg)) {
                    TranslateMessage(&msg);
                    DispatchMessageW(&msg);
                }
            }
        }

        // Icons are destroyed in WM_DESTROY; clean up here only if window never opened.
        for (int i = 0; i < 6; i++) {
            if (state.slots[i].hPreviewIcon) {
                DestroyIcon(state.slots[i].hPreviewIcon);
                state.slots[i].hPreviewIcon = nullptr;
            }
        }

        UnregisterClassW(kClass, hInst);
        if (SUCCEEDED(hrCo)) CoUninitialize();
        InterlockedExchange(&g_guiRunning, 0);
        return 0;
    }

    HANDLE LaunchDashboard(HWND hTrayHwnd) {
        if (InterlockedCompareExchange(&g_guiRunning, 1, 0) != 0) {
            HWND hDash = (HWND)InterlockedCompareExchangePointer(
                (volatile PVOID*)&g_dashboardHwnd, nullptr, nullptr);
            if (hDash && IsWindow(hDash)) {
                PostMessageW(hDash, WM_ACTIVATE_DASHBOARD, 0, 0);
            }
            return nullptr;
        }
        HANDLE h = CreateThread(nullptr, 0, GuiThreadProc,
                                reinterpret_cast<LPVOID>(hTrayHwnd), 0, nullptr);
        if (!h) InterlockedExchange(&g_guiRunning, 0);
        return h;
    }

} // namespace AudioSwapGui

// ─── Device selection data ────────────────────────────────────────────────────
// All functions below acquire g_stateLock for writes to shared slot data.

void LoadPriorityList() {
    WCHAR tmpIds[MAX_DEVICE_SLOTS][512] = {};
    int count = 0;
    for (int i = 0; i < MAX_DEVICE_SLOTS; i++) {
        WCHAR key[32];
        swprintf_s(key, L"priority%d", i + 1);
        Wh_GetStringValue(key, tmpIds[i], 512);
        if (tmpIds[i][0]) count = i + 1;
    }
    EnterCriticalSection(&g_stateLock);
    for (int i = 0; i < MAX_DEVICE_SLOTS; i++)
        lstrcpynW(g_priorityDevIds[i], tmpIds[i], 512);
    g_priorityCount = count;
    LeaveCriticalSection(&g_stateLock);
}

void LoadDeviceSelections() {
    // Read from Windhawk storage outside the lock (Wh_GetStringValue is thread-safe).
    WCHAR tmpIds[MAX_DEVICE_SLOTS][512]   = {};
    WCHAR tmpNames[MAX_DEVICE_SLOTS][256] = {};

    WCHAR keyId[32], keyName[32];
    for (int i = 0; i < MAX_DEVICE_SLOTS; i++) {
        swprintf_s(keyId,   L"Device%dId",   i + 1);
        swprintf_s(keyName, L"Device%dName", i + 1);
        Wh_GetStringValue(keyId,   tmpIds[i],   512);
        Wh_GetStringValue(keyName, tmpNames[i], 256);
    }

    EnterCriticalSection(&g_stateLock);
    for (int i = 0; i < MAX_DEVICE_SLOTS; i++) {
        lstrcpynW(g_cachedDevId[i],   tmpIds[i],   512);
        lstrcpynW(g_cachedDevName[i], tmpNames[i], 256);
    }
    LeaveCriticalSection(&g_stateLock);
}


static int ReadDeviceCountSetting() {
    WCHAR buf[8] = {};
    Wh_GetStringValue(L"deviceCount", buf, 8);
    int n = 0;
    for (const WCHAR* p = buf; *p >= L'0' && *p <= L'9'; p++)
        n = n * 10 + (*p - L'0');
    if (n < 2) n = 2;
    if (n > MAX_DEVICE_SLOTS) n = MAX_DEVICE_SLOTS;
    return n;
}

void LoadUserIconsAndSettings() {
    WCHAR badgeSetting[8] = {};
    BOOL hasBadgeSetting = Wh_GetStringValue(L"showVolumeBadge", badgeSetting, ARRAYSIZE(badgeSetting));
    InterlockedExchange(&g_showVolumeBadge,
                        (hasBadgeSetting && badgeSetting[0] == L'1') ? TRUE : FALSE);
    for (int i = 0; i < MAX_DEVICE_SLOTS; i++) {
        if (g_iconDev[i])    { DestroyIcon(g_iconDev[i]);      g_iconDev[i]     = nullptr; }
        if (g_hIconDevBmp[i]){ DeleteObject(g_hIconDevBmp[i]); g_hIconDevBmp[i] = nullptr; }
    }

    int newCount = ReadDeviceCountSetting();

    EnterCriticalSection(&g_stateLock);
    g_deviceSlotCount = newCount;
    LeaveCriticalSection(&g_stateLock);

    WCHAR iconKey[16], pathKey[32];
    for (int i = 0; i < newCount; i++) {
        swprintf_s(iconKey, L"icon%d", i + 1);
        WCHAR iconVal[32] = {};
        Wh_GetStringValue(iconKey, iconVal, 32);

        // Colored dot: preset key, or "custom" with "#RRGGBB" in icon%d_custom_path.
        // Empty or old AudioSwap icon names fall back to the slot's default color.
        if (!IsDotKey(iconVal)) wcscpy_s(iconVal, DefaultDotKey(i));
        WCHAR customColor[MAX_PATH] = {};
        if (wcscmp(iconVal, L"custom") == 0) {
            swprintf_s(pathKey, L"icon%d_custom_path", i + 1);
            Wh_GetStringValue(pathKey, customColor, MAX_PATH);
        }
        g_iconDev[i] = CreateDotIcon(DotColorFor(iconVal, customColor), 32);

        wcscpy_s(g_lastIconSetting[i], 32, iconVal);

        if (g_iconDev[i]) {
            ICONINFO ii = {};
            if (GetIconInfo(g_iconDev[i], &ii)) {
                g_hIconDevBmp[i] = ii.hbmColor;
                if (!g_hIconDevBmp[i]) {
                    g_hIconDevBmp[i] = ii.hbmMask;
                } else if (ii.hbmMask) {
                    DeleteObject(ii.hbmMask);
                }
            }
        }
    }
}


// ─── Tray icon rect ────────────────────────────────────────────────────────────

static void RefreshTrayIconRect() {
    HWND hwnd = g_trayHwnd;
    if (!hwnd) return;
    NOTIFYICONIDENTIFIER nii = {sizeof(nii)};
    nii.guidItem = AUDIOSWAP_TRAY_GUID;
    RECT newRect = {};
    if (SUCCEEDED(Shell_NotifyIconGetRect(&nii, &newRect)) &&
        newRect.right > newRect.left) {
        g_trayIconRect = newRect;
        KillTimer(hwnd, TRAY_RECT_INIT_TIMER);   // rect valid — stop retrying
    } else {
        // Explorer hasn't assigned screen coordinates to the icon yet.
        // Shell_NotifyIconGetRect is a query — it won't force Explorer to
        // finish its layout pass. Send NIM_MODIFY to give Explorer the
        // necessary nudge to compute the icon's position.
        NOTIFYICONDATAW nid = {sizeof(nid)};
        nid.hWnd     = hwnd;
        nid.uID      = TRAY_ICON_ID;
        nid.uFlags   = NIF_SHOWTIP | NIF_GUID;
        nid.guidItem = AUDIOSWAP_TRAY_GUID;
        Shell_NotifyIconW(NIM_MODIFY, &nid);
        SetTimer(hwnd, TRAY_RECT_INIT_TIMER, 200, nullptr);
    }
}

// ─── Mute helpers ─────────────────────────────────────────────────────────────
// COM is initialized by each caller's thread. Unknown reads never become false.
static BOOL GetEndpointMute(PCWSTR deviceId, BOOL* muted,
                            WCHAR* resolvedId = nullptr, size_t idCapacity = 0) {
    if (!muted) return FALSE;
    IMMDeviceEnumerator* pEnum = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), (void**)&pEnum))) return FALSE;
    IMMDevice* pDevice = nullptr;
    HRESULT hr = deviceId && deviceId[0] ? pEnum->GetDevice(deviceId, &pDevice) :
        pEnum->GetDefaultAudioEndpoint(eRender, eMultimedia, &pDevice);
    pEnum->Release();
    if (FAILED(hr) || !pDevice) return FALSE;
    if (resolvedId && idCapacity) {
        LPWSTR id = nullptr;
        hr = pDevice->GetId(&id);
        if (SUCCEEDED(hr) && id) lstrcpynW(resolvedId, id, (int)idCapacity);
        CoTaskMemFree(id);
        if (FAILED(hr)) { pDevice->Release(); return FALSE; }
    }
    IAudioEndpointVolume* pVol = nullptr;
    hr = pDevice->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                           nullptr, (void**)&pVol);
    pDevice->Release();
    if (FAILED(hr) || !pVol) return FALSE;
    hr = pVol->GetMute(muted);
    pVol->Release();
    return SUCCEEDED(hr);
}

static BOOL ApplyMute(PCWSTR deviceId, BOOL mute) {
    IMMDeviceEnumerator* pEnum = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), (void**)&pEnum))) return FALSE;
    IMMDevice* pDevice = nullptr;
    HRESULT hr = deviceId && deviceId[0] ? pEnum->GetDevice(deviceId, &pDevice) :
        pEnum->GetDefaultAudioEndpoint(eRender, eMultimedia, &pDevice);
    pEnum->Release();
    if (FAILED(hr) || !pDevice) return FALSE;
    IAudioEndpointVolume* pVol = nullptr;
    hr = pDevice->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                           nullptr, (void**)&pVol);
    pDevice->Release();
    if (FAILED(hr) || !pVol) return FALSE;
    hr = pVol->SetMute(mute, &kVolumeChangeCtx);
    pVol->Release();
    return SUCCEEDED(hr);
}

static void TrackOwnedMute(PCWSTR id) {
    if (!id || !id[0]) return;
    EnterCriticalSection(&g_stateLock);
    if (std::find(g_ownedMuteIds.begin(), g_ownedMuteIds.end(), id) == g_ownedMuteIds.end())
        g_ownedMuteIds.emplace_back(id);
    LeaveCriticalSection(&g_stateLock);
}

static void UntrackOwnedMute(PCWSTR id) {
    EnterCriticalSection(&g_stateLock);
    g_ownedMuteIds.erase(std::remove(g_ownedMuteIds.begin(), g_ownedMuteIds.end(),
                                    std::wstring(id)), g_ownedMuteIds.end());
    LeaveCriticalSection(&g_stateLock);
}

// Explicit Unmute affects every active output. Ownership is reserved for
// outputs this session actually changed from unmuted to muted.
static BOOL ApplyMuteAll(BOOL mute) {
    IMMDeviceEnumerator* pEnum = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), (void**)&pEnum))) return FALSE;
    IMMDeviceCollection* pCol = nullptr;
    HRESULT hr = pEnum->EnumAudioEndpoints(eRender, DEVICE_STATE_ACTIVE, &pCol);
    pEnum->Release();
    if (FAILED(hr) || !pCol) return FALSE;
    UINT count = 0;
    bool allOk = SUCCEEDED(pCol->GetCount(&count)) && count > 0;
    for (UINT i = 0; i < count; i++) {
        IMMDevice* pDev = nullptr;
        if (FAILED(pCol->Item(i, &pDev)) || !pDev) { allOk = false; continue; }
        LPWSTR id = nullptr;
        IAudioEndpointVolume* pVol = nullptr;
        if (FAILED(pDev->GetId(&id)) || !id ||
            FAILED(pDev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                                  nullptr, (void**)&pVol)) || !pVol) {
            allOk = false;
        } else {
            BOOL wasMuted = FALSE;
            if (FAILED(pVol->GetMute(&wasMuted))) {
                allOk = false;
            } else if (wasMuted != mute) {
                if (SUCCEEDED(pVol->SetMute(mute, &kVolumeChangeCtx))) {
                    if (mute) TrackOwnedMute(id);
                    else UntrackOwnedMute(id);
                } else {
                    allOk = false;
                }
            } else if (!mute) {
                UntrackOwnedMute(id);
            }
        }
        if (pVol) pVol->Release();
        CoTaskMemFree(id);
        pDev->Release();
    }
    pCol->Release();
    return allOk ? TRUE : FALSE;
}

// Automatic cleanup restores only endpoint changes owned by this session.
static void RestoreMute() {
    std::vector<std::wstring> owned;
    EnterCriticalSection(&g_stateLock);
    owned = g_ownedMuteIds;
    g_isMutedByUs = false;
    g_mutedDeviceId[0] = L'\0';
    LeaveCriticalSection(&g_stateLock);
    for (const auto& id : owned) {
        BOOL muted = FALSE;
        if (GetEndpointMute(id.c_str(), &muted) &&
            (!muted || ApplyMute(id.c_str(), FALSE)))
            UntrackOwnedMute(id.c_str());
    }
}

static void RestoreMuteExternal() {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    if (FAILED(hrCo) && hrCo != RPC_E_CHANGED_MODE) return;
    RestoreMute();
    if (SUCCEEDED(hrCo)) CoUninitialize();
}

// Called on the COM-initialized tray thread.
static void ToggleMuteCurrentDevice() {
    BOOL actualMuted = FALSE;
    WCHAR currentId[512] = {};
    if (!GetEndpointMute(nullptr, &actualMuted, currentId, ARRAYSIZE(currentId))) {
        Wh_Log(L"Cannot read current output mute state");
        return;
    }
    BOOL requested = !actualMuted;
    if (InterlockedOr(&g_persistentMute, 0)) {
        BOOL complete = ApplyMuteAll(requested);
        EnterCriticalSection(&g_stateLock);
        g_isMutedByUs = requested && complete;
        g_mutedDeviceId[0] = L'\0';
        LeaveCriticalSection(&g_stateLock);
        if (!complete) Wh_Log(L"Global output mute operation was incomplete");
    } else if (ApplyMute(currentId, requested)) {
        if (requested) TrackOwnedMute(currentId);
        else UntrackOwnedMute(currentId);
        EnterCriticalSection(&g_stateLock);
        g_isMutedByUs = requested;
        lstrcpynW(g_mutedDeviceId, requested ? currentId : L"", ARRAYSIZE(g_mutedDeviceId));
        LeaveCriticalSection(&g_stateLock);
    } else {
        Wh_Log(L"SetMute failed for current output");
    }
}
// ─── Device-state check ───────────────────────────────────────────────────────

static bool IsDeviceActive(IMMDeviceEnumerator* pEnum, PCWSTR deviceId) {
    if (!deviceId || !deviceId[0]) return false;
    IMMDevice* pDevice = nullptr;
    if (FAILED(pEnum->GetDevice(deviceId, &pDevice))) return false;
    DWORD state = 0;
    bool active = SUCCEEDED(pDevice->GetState(&state)) && (state == DEVICE_STATE_ACTIVE);
    pDevice->Release();
    return active;
}

// ─── IMMNotificationClient ────────────────────────────────────────────────────

class AudioDeviceNotifier : public IMMNotificationClient {
    volatile LONG m_ref;
public:
    AudioDeviceNotifier() : m_ref(1) {}
    virtual ~AudioDeviceNotifier() = default;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IMMNotificationClient)) {
            *ppv = static_cast<IMMNotificationClient*>(this);
            AddRef(); return S_OK;
        }
        *ppv = nullptr; return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(InterlockedIncrement(&m_ref));
    }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG r = InterlockedDecrement(&m_ref);
        if (r == 0) delete this;
        return static_cast<ULONG>(r);
    }

    // Callbacks are fired on an OS thread — only PostMessageW is safe here.
    // Common helper: forward device changes to the dashboard if open.
    static void ForwardToDashboard() {
        HWND dash = (HWND)InterlockedCompareExchangePointer(
            (volatile PVOID*)&g_dashboardHwnd, nullptr, nullptr);
        if (dash) PostMessageW(dash, WM_REFRESH_DEVICE_LIST, 0, 0);
    }

    HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(
        EDataFlow flow, ERole role, LPCWSTR) override
    {
        if (flow == eRender && role == eMultimedia) {
            HWND hwnd = (HWND)InterlockedCompareExchangePointer(
                (volatile PVOID*)&g_trayHwnd, nullptr, nullptr);
            if (hwnd) {
                // Rebind the IAudioEndpointVolumeCallback before refreshing the
                // tooltip — the live dB readout depends on tracking the *current*
                // default endpoint, not the previous one.
                PostMessageW(hwnd, WM_REBIND_VOLUME_CALLBACK, 0, 0);
                PostMessageW(hwnd, WM_UPDATE_TRAY_STATE, 0, 0);
            }
            // The active output changed: re-read the battery of the new one now.
            if (g_batteryWakeEvent) SetEvent(g_batteryWakeEvent);
            ForwardToDashboard();
        }
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR pwstrDeviceId) override {
        HWND hwnd = (HWND)InterlockedCompareExchangePointer(
            (volatile PVOID*)&g_trayHwnd, nullptr, nullptr);
        if (hwnd) {
            PostMessageW(hwnd, WM_UPDATE_TRAY_STATE, 0, 0);
            if (pwstrDeviceId && pwstrDeviceId[0]) {
                size_t idLen = wcslen(pwstrDeviceId) + 1;
                WCHAR* idCopy = new WCHAR[idLen];
                wcscpy_s(idCopy, idLen, pwstrDeviceId);
                if (!PostMessageW(hwnd, WM_PRIORITY_DEVICE_ACTIVE, 0, (LPARAM)idCopy))
                    delete[] idCopy;
            }
        }
        ForwardToDashboard();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR) override {
        HWND hwnd = (HWND)InterlockedCompareExchangePointer(
            (volatile PVOID*)&g_trayHwnd, nullptr, nullptr);
        if (hwnd) PostMessageW(hwnd, WM_UPDATE_TRAY_STATE, 0, 0);
        ForwardToDashboard();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR pwstrDeviceId, DWORD newState) override {
        HWND hwnd = (HWND)InterlockedCompareExchangePointer(
            (volatile PVOID*)&g_trayHwnd, nullptr, nullptr);
        if (hwnd) {
            PostMessageW(hwnd, WM_UPDATE_TRAY_STATE, 0, 0);
            if (newState == DEVICE_STATE_ACTIVE && pwstrDeviceId && pwstrDeviceId[0]) {
                size_t idLen = wcslen(pwstrDeviceId) + 1;
                WCHAR* idCopy = new WCHAR[idLen];
                wcscpy_s(idCopy, idLen, pwstrDeviceId);
                if (!PostMessageW(hwnd, WM_PRIORITY_DEVICE_ACTIVE, 0, (LPARAM)idCopy))
                    delete[] idCopy;
            }
        }
        // A headset dongle or Bluetooth headset came or went.
        if (g_batteryWakeEvent) SetEvent(g_batteryWakeEvent);
        ForwardToDashboard();
        return S_OK;
    }
    HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(
        LPCWSTR, const PROPERTYKEY) override { return S_OK; }
};

// IAudioEndpointVolumeCallback — fires on volume / mute changes from ANY source
// (volume keys, slider popup, Action Center, other apps). Posts WM_UPDATE_TRAY_STATE
// to refresh the tooltip's live dB readout. Self-triggered changes (slider popup)
// carry the kVolumeChangeCtx sentinel; we still refresh on those — the tooltip
// should reflect the new value regardless of who moved the slider.
class VolNotifier : public IAudioEndpointVolumeCallback {
    volatile LONG m_ref;
    LONG m_generation;
    volatile LONG m_lastMute;
public:
    VolNotifier(LONG generation, LONG initialMute)
        : m_ref(1), m_generation(generation), m_lastMute(initialMute) {}
    virtual ~VolNotifier() = default;

    HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppv) override {
        if (riid == __uuidof(IUnknown) || riid == __uuidof(IAudioEndpointVolumeCallback)) {
            *ppv = static_cast<IAudioEndpointVolumeCallback*>(this);
            AddRef(); return S_OK;
        }
        *ppv = nullptr; return E_NOINTERFACE;
    }
    ULONG STDMETHODCALLTYPE AddRef() override {
        return static_cast<ULONG>(InterlockedIncrement(&m_ref));
    }
    ULONG STDMETHODCALLTYPE Release() override {
        LONG r = InterlockedDecrement(&m_ref);
        if (r == 0) delete this;
        return static_cast<ULONG>(r);
    }

    HRESULT STDMETHODCALLTYPE OnNotify(PAUDIO_VOLUME_NOTIFICATION_DATA data) override {
        if (!data) return E_POINTER;
        LONG previous = InterlockedExchange(&m_lastMute, data->bMuted ? 1 : 0);
        HWND hwnd = (HWND)InterlockedCompareExchangePointer(
            (volatile PVOID*)&g_trayHwnd, nullptr, nullptr);
        if (hwnd) {
            if ((previous != (data->bMuted ? 1 : 0) || !data->bMuted) &&
                !IsEqualGUID(data->guidEventContext, kVolumeChangeCtx))
                PostMessageW(hwnd, WM_EXTERNAL_MUTE, (WPARAM)m_generation, (LPARAM)(data->bMuted ? 1 : 0));
            PostMessageW(hwnd, WM_UPDATE_TRAY_STATE, 0, 0);
        }
        return S_OK;
    }
};

// Acquire IAudioEndpointVolume on the current default render endpoint and register
// VolNotifier. Idempotent — caller is responsible for first releasing the previous
// binding via UnbindEndpointVolume(). Tray-thread only.
static void BindEndpointVolume() {
    if (!g_notifEnum) return;
    IMMDevice* pDev = nullptr;
    if (FAILED(g_notifEnum->GetDefaultAudioEndpoint(eRender, eMultimedia, &pDev)) || !pDev)
        return;
    IAudioEndpointVolume* pVol = nullptr;
    if (SUCCEEDED(pDev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                                 nullptr, (void**)&pVol)) && pVol) {
        g_pEndpointVol = pVol;
        LPWSTR id = nullptr;
        g_boundRenderId[0] = L'\0';
        if (SUCCEEDED(pDev->GetId(&id)) && id) {
            lstrcpynW(g_boundRenderId, id, ARRAYSIZE(g_boundRenderId));
            CoTaskMemFree(id);
        }
        BOOL initialMute = FALSE;
        LONG generation = ++g_bindingGeneration;
        if (!g_pVolNotifier) g_pVolNotifier = new VolNotifier(generation,
            SUCCEEDED(g_pEndpointVol->GetMute(&initialMute)) ? (initialMute ? 1 : 0) : -1);
        g_pEndpointVol->RegisterControlChangeNotify(g_pVolNotifier);
    }
    pDev->Release();
}

static void UnbindEndpointVolume() {
    ++g_bindingGeneration;
    g_boundRenderId[0] = L'\0';
    if (g_pEndpointVol && g_pVolNotifier) {
        g_pEndpointVol->UnregisterControlChangeNotify(g_pVolNotifier);
    }
    if (g_pVolNotifier) { g_pVolNotifier->Release(); g_pVolNotifier = nullptr; }
    if (g_pEndpointVol) { g_pEndpointVol->Release(); g_pEndpointVol = nullptr; }
}

// Scrolling over the icon uses Raw Input (RegisterRawInputDevices + WM_INPUT in TrayWndProc)
// instead of WH_MOUSE_LL. Raw Input is delivered outside the hook chain, so no
// other WH_MOUSE_LL hook (e.g., Monitor Sleep Button) can block it.

// ─── Muted icon overlay ───────────────────────────────────────────────────────

// Muted: the output's dot is replaced by a red cross (anti-aliased, with a
// darker rim like the dots so it stays visible on light and dark taskbars).
static const COLORREF kMutedCrossColor = RGB(228, 32, 32);

static HICON CreateCrossIcon(COLORREF color, int size = 32) {
    std::vector<DWORD> px(size * size, 0);
    const int rowBytes = ((size + 15) / 16) * 2;
    std::vector<BYTE> maskBits(rowBytes * size, 0xFF);  // 1 = transparent
    const float lo = size * 0.14f, hi = size * 0.86f;   // arm ends, along the diagonal
    const float halfCore = size * 0.085f;
    const float halfAll  = halfCore + std::max(1.0f, size / 26.0f);
    const BYTE r = GetRValue(color), g = GetGValue(color), b = GetBValue(color);
    const BYTE rr = (BYTE)(r * 0.55f), rg = (BYTE)(g * 0.55f), rb = (BYTE)(b * 0.55f);
    const int SS = 4;  // 4x4 supersampling
    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            int nIn = 0, nRim = 0;
            for (int sy = 0; sy < SS; sy++) {
                for (int sx = 0; sx < SS; sx++) {
                    float fx = x + (sx + 0.5f) / SS, fy = y + (sy + 0.5f) / SS;
                    // "\" arm: along = (x+y)/2, distance |x-y|/sqrt2.
                    // "/" arm: along = (x-y+size)/2, distance |x+y-size|/sqrt2.
                    float d = 1e9f;
                    float a1 = (fx + fy) * 0.5f, a2 = (fx - fy + size) * 0.5f;
                    if (a1 >= lo && a1 <= hi) d = std::min(d, std::abs(fx - fy) * 0.70710678f);
                    if (a2 >= lo && a2 <= hi) d = std::min(d, std::abs(fx + fy - size) * 0.70710678f);
                    if (d <= halfCore) nIn++;
                    else if (d <= halfAll) nRim++;
                }
            }
            int n = nIn + nRim;
            if (!n) continue;
            BYTE a = (BYTE)(n * 255 / (SS * SS));
            BYTE pr = (BYTE)((r * nIn + rr * nRim) / n);
            BYTE pg = (BYTE)((g * nIn + rg * nRim) / n);
            BYTE pb = (BYTE)((b * nIn + rb * nRim) / n);
            px[y * size + x] = ((DWORD)a << 24) | ((DWORD)pr << 16) | ((DWORD)pg << 8) | pb;
            maskBits[y * rowBytes + x / 8] &= (BYTE)~(0x80 >> (x % 8));
        }
    }
    HDC screen = GetDC(nullptr);
    if (!screen) return nullptr;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    void* bits = nullptr;
    HBITMAP hColor = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, &bits, nullptr, 0);
    ReleaseDC(nullptr, screen);
    HBITMAP hMask = CreateBitmap(size, size, 1, 1, maskBits.data());
    HICON icon = nullptr;
    if (hColor && hMask && bits) {
        memcpy(bits, px.data(), px.size() * sizeof(DWORD));
        ICONINFO ii = {};
        ii.fIcon = TRUE;
        ii.hbmColor = hColor;
        ii.hbmMask = hMask;
        icon = CreateIconIndirect(&ii);
    }
    if (hColor) DeleteObject(hColor);
    if (hMask) DeleteObject(hMask);
    return icon;
}

static HICON CreateVolumeBadgeIcon(HICON base, int volume, bool muted) {
    if (!base || volume < 0 || volume > 100) return nullptr;
    int size = GetSystemMetrics(SM_CXSMICON);
    if (size < 16) size = 16;
    HDC screen = GetDC(nullptr);
    if (!screen) return nullptr;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    DWORD* pixels = nullptr;
    HBITMAP color = CreateDIBSection(screen, &bi, DIB_RGB_COLORS,
                                     (void**)&pixels, nullptr, 0);
    HBITMAP mask = CreateBitmap(size, size, 1, 1, nullptr);
    HDC dc = CreateCompatibleDC(screen);
    HDC maskDc = CreateCompatibleDC(screen);
    if (!color || !mask || !dc || !maskDc) {
        if (dc) DeleteDC(dc);
        if (maskDc) DeleteDC(maskDc);
        if (color) DeleteObject(color);
        if (mask) DeleteObject(mask);
        ReleaseDC(nullptr, screen);
        return nullptr;
    }
    HBITMAP oldColor = (HBITMAP)SelectObject(dc, color);
    HBITMAP oldMask = (HBITMAP)SelectObject(maskDc, mask);
    memset(pixels, 0, size * size * sizeof(DWORD));
    PatBlt(maskDc, 0, 0, size, size, WHITENESS);
    int badgeTop = (size * 17) / 32;
    // The dot is drawn smaller, centered above the number, so both stay visible.
    int dotX = (size - badgeTop) / 2;
    DrawIconEx(dc, dotX, 0, base, badgeTop, badgeTop, 0, nullptr, DI_NORMAL);
    DrawIconEx(maskDc, dotX, 0, base, badgeTop, badgeTop, 0, nullptr, DI_MASK);

    RECT badge = {0, badgeTop, size, size};
    HBRUSH background = CreateSolidBrush(muted ? RGB(180, 35, 35) : RGB(24, 24, 24));
    FillRect(dc, &badge, background);
    DeleteObject(background);
    PatBlt(maskDc, 0, badgeTop, size, size - badgeTop, BLACKNESS);

    int fontH = (volume == 100) ? -(size * 15 / 32) : -(size * 18 / 32);
    HFONT font = CreateFontW(fontH, 0, 0, 0, FW_BOLD,
                             FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                             OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             ANTIALIASED_QUALITY, DEFAULT_PITCH, L"Segoe UI");
    HFONT oldFont = font ? (HFONT)SelectObject(dc, font) : nullptr;
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, RGB(255, 255, 255));
    WCHAR text[4];
    swprintf_s(text, L"%d", volume);
    DrawTextW(dc, text, -1, &badge, DT_SINGLELINE | DT_CENTER | DT_VCENTER);
    if (font) { SelectObject(dc, oldFont); DeleteObject(font); }
    for (int y = badgeTop; y < size; y++)
        for (int x = 0; x < size; x++) pixels[y * size + x] |= 0xFF000000;
    SelectObject(dc, oldColor);
    SelectObject(maskDc, oldMask);
    ICONINFO ii = {};
    ii.fIcon = TRUE;
    ii.hbmColor = color;
    ii.hbmMask = mask;
    HICON icon = CreateIconIndirect(&ii);
    DeleteObject(color);
    DeleteObject(mask);
    DeleteDC(dc);
    DeleteDC(maskDc);
    ReleaseDC(nullptr, screen);
    return icon;
}

// ─── Headset battery ──────────────────────────────────────────────────────────
// Runs on its own thread (g_batteryThread) so that a slow or unresponsive
// headset never blocks the tray icon. Supported:
//  * Fractal Design Scape (USB dongle 36BC:0001 or USB-C cable 36BC:2001).
//  * Bluetooth devices whose battery level Windows exposes (the same value as
//    Settings > Bluetooth & devices).
// Adding another USB headset means adding one more Poll... function below
// (see Taskbar Wireless Battery Widget for protocols of many other brands).

namespace HeadsetBattery {

// DEVPKEY_Device_ContainerId. Defined locally instead of through devpkey.h /
// initguid.h so the GUID definitions can't clash with -luuid.
static const DEVPROPKEY kDevContainerId =
    {{0x8C7ED206, 0x3F8A, 0x4827, {0xB3, 0xAB, 0xAE, 0x9E, 0x1F, 0xAE, 0xFC, 0x6C}}, 2};
// The same key, as an IPropertyStore PROPERTYKEY for audio endpoints.
static const PROPERTYKEY kPkeyContainerId =
    {{0x8C7ED206, 0x3F8A, 0x4827, {0xB3, 0xAB, 0xAE, 0x9E, 0x1F, 0xAE, 0xFC, 0x6C}}, 2};
// Bluetooth battery level (BYTE, percent), as shown in Windows Settings.
static const DEVPROPKEY kBtBattery =
    {{0x104EA319, 0x6EE2, 0x4701, {0xBD, 0x47, 0x8D, 0xDB, 0xF4, 0x25, 0xBB, 0xE5}}, 2};
// DEVPKEY_Bluetooth_... "is connected" (DEVPROP_BOOLEAN).
static const DEVPROPKEY kBtIsConnected =
    {{0x83DA6326, 0x97A6, 0x4088, {0x94, 0x53, 0xA1, 0x92, 0x3F, 0x57, 0x3B, 0x29}}, 15};
// Bluetooth class of device (UINT32).
static const DEVPROPKEY kBtClassOfDevice =
    {{0x2BD67D8B, 0x8BEB, 0x48D5, {0x87, 0xE0, 0x6C, 0xDA, 0x34, 0x28, 0x04, 0x0A}}, 10};
// DEVPKEY_Device_FriendlyName / DEVPKEY_Device_DeviceDesc.
static const DEVPROPKEY kDevFriendlyName =
    {{0xA45C254E, 0xDF1C, 0x4EFD, {0x80, 0x20, 0x67, 0xD1, 0x46, 0xA8, 0x50, 0xE0}}, 14};
static const DEVPROPKEY kDevDeviceDesc =
    {{0xA45C254E, 0xDF1C, 0x4EFD, {0x80, 0x20, 0x67, 0xD1, 0x46, 0xA8, 0x50, 0xE0}}, 2};

static std::wstring GuidString(const GUID& g) {
    WCHAR buf[64] = {};
    StringFromGUID2(g, buf, ARRAYSIZE(buf));
    return buf;
}

static std::wstring Lower(std::wstring s) {
    for (auto& ch : s) ch = (WCHAR)towlower(ch);
    return s;
}

// What the battery should be read for: the active output, or any headset.
struct Scope {
    bool any = false;
    std::wstring container;     // container id of the default output, "" if unknown
    std::wstring endpointName;  // friendly name of the default output
};

static Scope GetScope(bool any) {
    Scope scope;
    scope.any = any;
    IMMDeviceEnumerator* pEnum = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), (void**)&pEnum)))
        return scope;
    IMMDevice* pDev = nullptr;
    if (SUCCEEDED(pEnum->GetDefaultAudioEndpoint(eRender, eMultimedia, &pDev)) && pDev) {
        IPropertyStore* pStore = nullptr;
        if (SUCCEEDED(pDev->OpenPropertyStore(STGM_READ, &pStore)) && pStore) {
            PROPVARIANT v; PropVariantInit(&v);
            if (SUCCEEDED(pStore->GetValue(kPkeyContainerId, &v)) && v.vt == VT_CLSID && v.puuid)
                scope.container = GuidString(*v.puuid);
            PropVariantClear(&v);
            PropVariantInit(&v);
            if (SUCCEEDED(pStore->GetValue(PKEY_Device_FriendlyName, &v)) &&
                v.vt == VT_LPWSTR && v.pwszVal)
                scope.endpointName = v.pwszVal;
            PropVariantClear(&v);
            pStore->Release();
        }
        pDev->Release();
    }
    pEnum->Release();
    return scope;
}

// Container id of the device a HID interface path belongs to.
static std::wstring ContainerOfInterface(const std::wstring& path) {
    HDEVINFO di = SetupDiCreateDeviceInfoList(nullptr, nullptr);
    if (di == INVALID_HANDLE_VALUE) return L"";
    std::wstring result;
    SP_DEVICE_INTERFACE_DATA ifd = {sizeof(ifd)};
    SP_DEVINFO_DATA dd = {sizeof(dd)};
    GUID g = {};
    DEVPROPTYPE t = 0;
    // The detail call fails for lack of a buffer, but still fills in dd.
    if (SetupDiOpenDeviceInterfaceW(di, path.c_str(), 0, &ifd) &&
        SetupDiGetDeviceInterfaceDetailW(di, &ifd, nullptr, 0, nullptr, &dd) == FALSE &&
        dd.DevInst &&
        SetupDiGetDevicePropertyW(di, &dd, &kDevContainerId, &t, (PBYTE)&g, sizeof(g), nullptr, 0) &&
        t == DEVPROP_TYPE_GUID)
        result = GuidString(g);
    SetupDiDestroyDeviceInfoList(di);
    return result;
}

// ── Minimal overlapped HID handle (adapted from Taskbar Wireless Battery Widget) ──
class HidHandle {
public:
    HidHandle() = default;
    ~HidHandle() { Close(); }
    HidHandle(const HidHandle&) = delete;
    HidHandle& operator=(const HidHandle&) = delete;

    bool Open(const std::wstring& path, USHORT inLen, USHORT outLen) {
        Close();
        h_ = CreateFileW(path.c_str(), GENERIC_READ | GENERIC_WRITE,
                         FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr, OPEN_EXISTING,
                         FILE_FLAG_OVERLAPPED, nullptr);
        inLen_ = inLen;
        outLen_ = outLen;
        return ok();
    }
    void Close() {
        if (h_ != INVALID_HANDLE_VALUE) CloseHandle(h_);
        h_ = INVALID_HANDLE_VALUE;
    }
    bool ok() const { return h_ != INVALID_HANDLE_VALUE; }
    void Flush() { if (ok()) HidD_FlushQueue(h_); }

    // data[0] is the report id; the buffer is zero-padded to the report length.
    bool Write(const std::vector<BYTE>& data, int timeoutMs = 500) {
        if (!ok() || !outLen_ || data.empty()) return false;
        std::vector<BYTE> buf(outLen_, 0);
        memcpy(buf.data(), data.data(), std::min(buf.size(), data.size()));
        OVERLAPPED ov = {};
        ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!ov.hEvent) return false;
        DWORD n = 0;
        bool done = false;
        if (WriteFile(h_, buf.data(), (DWORD)buf.size(), nullptr, &ov) ||
            GetLastError() == ERROR_IO_PENDING) {
            if (WaitForSingleObject(ov.hEvent, (DWORD)timeoutMs) == WAIT_OBJECT_0) {
                done = GetOverlappedResult(h_, &ov, &n, FALSE) != FALSE;
            } else {
                CancelIo(h_);
                done = GetOverlappedResult(h_, &ov, &n, TRUE) != FALSE;
            }
        }
        CloseHandle(ov.hEvent);
        return done;
    }

    // One input report into buf. A leading 0 ("no report id") is dropped.
    // Returns the byte count, or -1 on timeout or error.
    int Read(std::vector<BYTE>& buf, int timeoutMs) {
        if (!ok() || !inLen_) return -1;
        std::vector<BYTE> tmp(inLen_, 0);
        OVERLAPPED ov = {};
        ov.hEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (!ov.hEvent) return -1;
        DWORD got = 0;
        bool done = false;
        if (ReadFile(h_, tmp.data(), (DWORD)tmp.size(), nullptr, &ov) ||
            GetLastError() == ERROR_IO_PENDING) {
            if (timeoutMs > 0 && WaitForSingleObject(ov.hEvent, (DWORD)timeoutMs) == WAIT_OBJECT_0) {
                done = GetOverlappedResult(h_, &ov, &got, FALSE) != FALSE;
            } else {
                CancelIo(h_);
                done = GetOverlappedResult(h_, &ov, &got, TRUE) != FALSE;
            }
        }
        CloseHandle(ov.hEvent);
        if (!done || got == 0) return -1;
        size_t off = tmp[0] == 0 ? 1 : 0;
        buf.assign(tmp.begin() + off, tmp.begin() + got);
        return (int)buf.size();
    }

private:
    HANDLE h_ = INVALID_HANDLE_VALUE;
    USHORT inLen_ = 0, outLen_ = 0;
};

// ── Fractal Design Scape ──────────────────────────────────────────────────────
// Protocol as documented in Taskbar Wireless Battery Widget (from Fractal's own
// WebHID configurator, Adjust Pro): vendor collection FF00/0001, output report
// 0x02 = [0x02][device type][command]; reply input report 0x02 echoes type and
// command. GET_DEVICE_STATE = 0x21, device type 0x11 = dongle, 0xF1 = headset.
// Dongle reply byte 4 = 1 when the headset is linked. Headset reply byte 15 =
// battery percent, byte 23 = 1 on the USB cable (used as "charging").
namespace Fractal {

// Matched by device path below: VID 36BC, PID 0001 (dongle) / 2001 (USB-C cable).
constexpr BYTE   kReportId     = 0x02;
constexpr BYTE   kTypeDongle   = 0x11;
constexpr BYTE   kTypeHeadset  = 0xF1;
constexpr BYTE   kGetState     = 0x21;

static bool GetState(HidHandle& d, BYTE type, std::vector<BYTE>& r) {
    d.Flush();
    if (!d.Write({kReportId, type, kGetState})) return false;
    ULONGLONG end = GetTickCount64() + 1000;
    for (;;) {
        int left = (int)((LONGLONG)end - (LONGLONG)GetTickCount64());
        if (left <= 0) return false;
        int n = d.Read(r, left);
        if (n < 0) return false;
        if (n >= 24 && r[0] == kReportId && r[1] == type && r[2] == kGetState) return true;
    }
}

struct Candidate { std::wstring path; bool cable; USHORT inLen, outLen; };

static std::vector<Candidate> FindCollections() {
    std::vector<Candidate> found;
    GUID hidGuid;
    HidD_GetHidGuid(&hidGuid);
    HDEVINFO di = SetupDiGetClassDevsW(&hidGuid, nullptr, nullptr,
                                       DIGCF_PRESENT | DIGCF_DEVICEINTERFACE);
    if (di == INVALID_HANDLE_VALUE) return found;
    SP_DEVICE_INTERFACE_DATA ifd = {sizeof(ifd)};
    for (DWORD i = 0; SetupDiEnumDeviceInterfaces(di, nullptr, &hidGuid, i, &ifd); i++) {
        DWORD need = 0;
        SetupDiGetDeviceInterfaceDetailW(di, &ifd, nullptr, 0, &need, nullptr);
        if (!need) continue;
        std::vector<BYTE> buf(need);
        auto det = reinterpret_cast<SP_DEVICE_INTERFACE_DETAIL_DATA_W*>(buf.data());
        det->cbSize = sizeof(SP_DEVICE_INTERFACE_DETAIL_DATA_W);
        if (!SetupDiGetDeviceInterfaceDetailW(di, &ifd, det, need, nullptr, nullptr)) continue;
        std::wstring path = det->DevicePath;
        std::wstring lower = Lower(path);
        bool dongle = lower.find(L"vid_36bc&pid_0001") != std::wstring::npos;
        bool cable  = lower.find(L"vid_36bc&pid_2001") != std::wstring::npos;
        if (!dongle && !cable) continue;
        // Zero-access handle: enough to read the collection's capabilities.
        HANDLE h = CreateFileW(path.c_str(), 0, FILE_SHARE_READ | FILE_SHARE_WRITE,
                               nullptr, OPEN_EXISTING, 0, nullptr);
        if (h == INVALID_HANDLE_VALUE) continue;
        HIDP_CAPS caps = {};
        PHIDP_PREPARSED_DATA pp = nullptr;
        bool capsOk = false;
        if (HidD_GetPreparsedData(h, &pp)) {
            capsOk = HidP_GetCaps(pp, &caps) == HIDP_STATUS_SUCCESS;
            HidD_FreePreparsedData(pp);
        }
        CloseHandle(h);
        if (!capsOk || caps.UsagePage != 0xFF00 || caps.Usage != 0x0001 ||
            caps.OutputReportByteLength < 4 || caps.InputReportByteLength < 24)
            continue;
        found.push_back({path, cable, caps.InputReportByteLength, caps.OutputReportByteLength});
    }
    SetupDiDestroyDeviceInfoList(di);
    return found;
}

static bool Poll(const Scope& scope, BatteryReading& out) {
    bool nameMatches = Lower(scope.endpointName).find(L"scape") != std::wstring::npos;
    for (const auto& c : FindCollections()) {
        if (!scope.any && !nameMatches) {
            std::wstring cont = ContainerOfInterface(c.path);
            if (scope.container.empty() || cont != scope.container) {
                Wh_Log(L"Fractal Scape found, but not the active output (container %s vs %s)",
                       cont.c_str(), scope.container.c_str());
                continue;
            }
        }
        HidHandle d;
        if (!d.Open(c.path, c.inLen, c.outLen)) continue;
        BatteryReading r;
        r.found = true;
        lstrcpynW(r.name, L"Fractal Scape", ARRAYSIZE(r.name));
        std::vector<BYTE> buf;
        if (!c.cable) {
            if (!GetState(d, kTypeDongle, buf)) continue;
            if (buf[4] != 1) {  // dongle answers; headset off, out of range or on its stand
                r.connected = false;
                out = r;
                return true;
            }
        }
        if (!GetState(d, kTypeHeadset, buf) || buf[15] > 100) continue;
        r.connected = true;
        r.percent = buf[15];
        r.charging = buf[23] == 1;
        out = r;
        return true;
    }
    return false;
}

}  // namespace Fractal

// ── Bluetooth (battery level exposed by Windows) ─────────────────────────────
namespace Bluetooth {

static std::wstring StrProp(HDEVINFO di, SP_DEVINFO_DATA* dd, const DEVPROPKEY& key) {
    WCHAR buf[256] = {};
    DEVPROPTYPE t = 0;
    if (SetupDiGetDevicePropertyW(di, dd, &key, &t, (PBYTE)buf, sizeof(buf) - sizeof(WCHAR), nullptr, 0) &&
        t == DEVPROP_TYPE_STRING)
        return buf;
    return L"";
}

static bool Poll(const Scope& scope, BatteryReading& out) {
    if (!scope.any && scope.container.empty()) return false;
    HDEVINFO di = SetupDiGetClassDevsW(nullptr, nullptr, nullptr, DIGCF_ALLCLASSES | DIGCF_PRESENT);
    if (di == INVALID_HANDLE_VALUE) return false;

    struct Container {
        std::wstring name;
        bool  hasMain = false, mainConnected = false, isAudio = false;
        int   percent = -1;
        bool  batteryNodeConnected = false;
    };
    std::vector<std::pair<std::wstring, Container>> containers;
    auto get = [&](const std::wstring& id) -> Container& {
        for (auto& p : containers) if (p.first == id) return p.second;
        containers.push_back({id, Container{}});
        return containers.back().second;
    };

    SP_DEVINFO_DATA dd = {sizeof(dd)};
    for (DWORD i = 0; SetupDiEnumDeviceInfo(di, i, &dd); i++) {
        WCHAR inst[512];
        if (!SetupDiGetDeviceInstanceIdW(di, &dd, inst, ARRAYSIZE(inst), nullptr)) continue;
        if (wcsncmp(inst, L"BTHENUM\\", 8) && wcsncmp(inst, L"BTHLE\\", 6) &&
            wcsncmp(inst, L"BTHLEDEVICE\\", 12))
            continue;
        GUID g = {};
        DEVPROPTYPE t = 0;
        if (!SetupDiGetDevicePropertyW(di, &dd, &kDevContainerId, &t, (PBYTE)&g, sizeof(g), nullptr, 0) ||
            t != DEVPROP_TYPE_GUID)
            continue;
        std::wstring cid = GuidString(g);
        if (!scope.any && cid != scope.container) continue;
        Container& c = get(cid);

        DEVPROP_BOOLEAN conn = DEVPROP_TRUE;
        bool connKnown = SetupDiGetDevicePropertyW(di, &dd, &kBtIsConnected, &t, (PBYTE)&conn,
                                                   sizeof(conn), nullptr, 0) && t == DEVPROP_TYPE_BOOLEAN;
        if (!connKnown) conn = DEVPROP_TRUE;

        if (!wcsncmp(inst, L"BTHENUM\\DEV_", 12) || !wcsncmp(inst, L"BTHLE\\DEV_", 10)) {
            c.hasMain = true;
            // Classic and LE nodes can share one container: connected if either is.
            c.mainConnected = c.mainConnected || conn != DEVPROP_FALSE;
            std::wstring name = StrProp(di, &dd, kDevFriendlyName);
            if (name.empty()) name = StrProp(di, &dd, kDevDeviceDesc);
            if (!name.empty()) c.name = name;
            UINT32 cod = 0;
            if (SetupDiGetDevicePropertyW(di, &dd, &kBtClassOfDevice, &t, (PBYTE)&cod, sizeof(cod), nullptr, 0) &&
                t == DEVPROP_TYPE_UINT32 && ((cod >> 8) & 0x1F) == 0x04)  // major class: audio/video
                c.isAudio = true;
        }

        BYTE pct = 0;
        if (!SetupDiGetDevicePropertyW(di, &dd, &kBtBattery, &t, &pct, sizeof(pct), nullptr, 0) ||
            t != DEVPROP_TYPE_BYTE || pct > 100)
            continue;
        ULONG st = 0, prob = 0;
        if (CM_Get_DevNode_Status(&st, &prob, dd.DevInst, 0) == CR_SUCCESS && (st & DN_HAS_PROBLEM))
            continue;
        // Headphones keep their level on the Hands-Free node, which can read as
        // disconnected while audio runs over A2DP; prefer a live node.
        if (c.percent >= 0 && c.batteryNodeConnected && conn == DEVPROP_FALSE) continue;
        c.percent = pct;
        c.batteryNodeConnected = conn != DEVPROP_FALSE;
        if (c.name.empty()) c.name = StrProp(di, &dd, kDevFriendlyName);
    }
    SetupDiDestroyDeviceInfoList(di);

    for (const auto& [cid, c] : containers) {
        if (c.percent < 0) continue;
        bool connected = c.hasMain ? c.mainConnected : c.batteryNodeConnected;
        if (!connected) continue;
        if (scope.any && !c.isAudio) continue;  // "any headset": skip mice, keyboards, phones
        if (c.percent == 0) continue;           // Windows reports 0 for a level it never received
        BatteryReading r;
        r.found = true;
        r.connected = true;
        r.percent = c.percent;
        lstrcpynW(r.name, c.name.empty() ? L"Bluetooth headset" : c.name.c_str(), ARRAYSIZE(r.name));
        out = r;
        return true;
    }
    return false;
}

}  // namespace Bluetooth

static BatteryReading PollOnce() {
    BatteryReading r;
    Scope scope = GetScope(InterlockedOr(&g_batteryAlways, 0) != 0);
    if (Fractal::Poll(scope, r)) return r;
    if (Bluetooth::Poll(scope, r)) return r;
    return BatteryReading{};
}

static bool SameReading(const BatteryReading& a, const BatteryReading& b) {
    return a.found == b.found && a.connected == b.connected && a.percent == b.percent &&
           a.charging == b.charging && wcscmp(a.name, b.name) == 0;
}

static DWORD WINAPI ThreadProc(LPVOID) {
    HRESULT hrCo = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
    HANDLE waits[2] = {g_batteryStopEvent, g_batteryWakeEvent};
    DWORD timeout = 1500;  // first reading shortly after start, once the tray icon exists
    for (;;) {
        DWORD w = WaitForMultipleObjects(2, waits, FALSE, timeout);
        if (w == WAIT_OBJECT_0) break;
        if (w == WAIT_OBJECT_0 + 1) {
            // Device events come in bursts; let the new default output settle.
            if (WaitForSingleObject(g_batteryStopEvent, 1000) == WAIT_OBJECT_0) break;
            ResetEvent(g_batteryWakeEvent);
        }
        BatteryReading r;
        if (InterlockedOr(&g_batteryIndicator, 0) != BATT_IND_OFF) r = PollOnce();
        bool changed;
        EnterCriticalSection(&g_batteryLock);
        changed = !SameReading(r, g_battery);
        g_battery = r;
        LeaveCriticalSection(&g_batteryLock);
        if (changed) {
            Wh_Log(L"Battery: found=%d connected=%d percent=%d charging=%d (%s)",
                   r.found, r.connected, r.percent, r.charging, r.name);
            HWND hwnd = (HWND)InterlockedCompareExchangePointer(
                (volatile PVOID*)&g_trayHwnd, nullptr, nullptr);
            if (hwnd) PostMessageW(hwnd, WM_BATTERY_UPDATED, 0, 0);
        }
        timeout = (DWORD)InterlockedOr(&g_batteryPollMs, 0);
    }
    if (SUCCEEDED(hrCo)) CoUninitialize();
    return 0;
}

}  // namespace HeadsetBattery

static void LoadBatterySettings() {
    // "number" is the default; a saved "bar" value from earlier builds also maps to it.
    LONG indicator = BATT_IND_NUMBER;
    {
        auto s = WindhawkUtils::StringSetting::make(L"batteryIndicator");
        if (wcscmp(s, L"tooltip") == 0)      indicator = BATT_IND_TOOLTIP;
        else if (wcscmp(s, L"off") == 0)     indicator = BATT_IND_OFF;
    }
    LONG always = FALSE;
    {
        auto s = WindhawkUtils::StringSetting::make(L"batteryScope");
        always = wcscmp(s, L"always") == 0 ? TRUE : FALSE;
    }
    int pollSec = Wh_GetIntSetting(L"batteryPollSeconds");
    if (pollSec <= 0) pollSec = 60;
    pollSec = std::max(15, std::min(600, pollSec));
    int lowPct = std::max(0, std::min(50, Wh_GetIntSetting(L"batteryLowPercent")));

    InterlockedExchange(&g_batteryIndicator, indicator);
    InterlockedExchange(&g_batteryAlways, always);
    InterlockedExchange(&g_batteryPollMs, pollSec * 1000);
    InterlockedExchange(&g_batteryLowPct, lowPct);
}

static void StartBatteryThread() {
    g_batteryStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_batteryWakeEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!g_batteryStopEvent || !g_batteryWakeEvent) return;
    g_batteryThread = CreateThread(nullptr, 0, HeadsetBattery::ThreadProc, nullptr, 0, nullptr);
}

static void StopBatteryThread() {
    if (g_batteryThread) {
        SetEvent(g_batteryStopEvent);
        // A Fractal query is bounded to about 2 s (two 1 s replies).
        if (WaitForSingleObject(g_batteryThread, 5000) == WAIT_TIMEOUT)
            Wh_Log(L"Battery thread did not exit within 5 s — leaking handle to avoid race");
        else
            CloseHandle(g_batteryThread);
        g_batteryThread = nullptr;
    }
    HANDLE wake = g_batteryWakeEvent;
    g_batteryWakeEvent = nullptr;  // the device notifier checks this before SetEvent
    if (wake) CloseHandle(wake);
    if (g_batteryStopEvent) { CloseHandle(g_batteryStopEvent); g_batteryStopEvent = nullptr; }
}

static COLORREF BatteryColor(int percent, bool charging) {
    if (charging) return RGB(64, 156, 255);
    if (percent <= (int)InterlockedOr(&g_batteryLowPct, 0)) return RGB(232, 48, 48);
    return RGB(76, 200, 90);
}

// Draws the battery percentage in a band at the top of `base` (the volume badge
// uses the bottom band).
static HICON CreateBatteryOverlayIcon(HICON base, int percent, bool charging,
                                      LONG style, bool volumeBadgeShown) {
    if (!base || percent < 0 || percent > 100) return nullptr;
    if (style != BATT_IND_NUMBER) return nullptr;
    int size = GetSystemMetrics(SM_CXSMICON);
    if (size < 16) size = 16;
    HDC screen = GetDC(nullptr);
    if (!screen) return nullptr;
    BITMAPINFO bi = {};
    bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biWidth = size;
    bi.bmiHeader.biHeight = -size;
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    DWORD* pixels = nullptr;
    HBITMAP color = CreateDIBSection(screen, &bi, DIB_RGB_COLORS, (void**)&pixels, nullptr, 0);
    HBITMAP mask = CreateBitmap(size, size, 1, 1, nullptr);
    HDC dc = CreateCompatibleDC(screen);
    HDC maskDc = CreateCompatibleDC(screen);
    if (!color || !mask || !dc || !maskDc || !pixels) {
        if (dc) DeleteDC(dc);
        if (maskDc) DeleteDC(maskDc);
        if (color) DeleteObject(color);
        if (mask) DeleteObject(mask);
        ReleaseDC(nullptr, screen);
        return nullptr;
    }
    HBITMAP oldColor = (HBITMAP)SelectObject(dc, color);
    HBITMAP oldMask = (HBITMAP)SelectObject(maskDc, mask);
    memset(pixels, 0, size * size * sizeof(DWORD));
    PatBlt(maskDc, 0, 0, size, size, WHITENESS);
    DrawIconEx(dc, 0, 0, base, size, size, 0, nullptr, DI_NORMAL);
    DrawIconEx(maskDc, 0, 0, base, size, size, 0, nullptr, DI_MASK);
    GdiFlush();

    COLORREF fill = BatteryColor(percent, charging);

    int bandH = (size * 15) / 32;
    RECT band = {0, 0, size, bandH};
    HBRUSH bg = CreateSolidBrush(RGB(24, 24, 24));
    FillRect(dc, &band, bg);
    DeleteObject(bg);
    PatBlt(maskDc, 0, 0, size, bandH, BLACKNESS);
    int fontH = (percent == 100) ? -(size * 13 / 32) : -(size * 15 / 32);
    HFONT font = CreateFontW(fontH, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                             OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                             DEFAULT_PITCH, L"Segoe UI");
    HFONT oldFont = font ? (HFONT)SelectObject(dc, font) : nullptr;
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, fill);
    WCHAR text[4];
    swprintf_s(text, L"%d", percent);
    DrawTextW(dc, text, -1, &band, DT_SINGLELINE | DT_CENTER | DT_VCENTER | DT_NOCLIP);
    if (font) { SelectObject(dc, oldFont); DeleteObject(font); }
    GdiFlush();
    for (int y = 0; y < bandH; y++)
        for (int x = 0; x < size; x++) pixels[y * size + x] |= 0xFF000000;

    SelectObject(dc, oldColor);
    SelectObject(maskDc, oldMask);
    ICONINFO ii = {};
    ii.fIcon = TRUE;
    ii.hbmColor = color;
    ii.hbmMask = mask;
    HICON icon = CreateIconIndirect(&ii);
    DeleteObject(color);
    DeleteObject(mask);
    DeleteDC(dc);
    DeleteDC(maskDc);
    ReleaseDC(nullptr, screen);
    return icon;
}

// ─── Tray tip ─────────────────────────────────────────────────────────────────

static WCHAR s_lastDev[256]  = {};
static HICON s_lastIcon      = nullptr;
static bool  s_lastMuted     = false;
static bool  s_lastMuteKnown = false;
static int   s_lastVolume    = -1;
static int   s_lastBattSig   = -100;

void UpdateTrayTip(HWND hWnd, BOOL isAdd) {
    // Snapshot shared state under lock (no COM inside the lock).
    WCHAR localDevIds[MAX_DEVICE_SLOTS][512] = {};
    int   localSlotCount;
    bool  localMuted = false;

    EnterCriticalSection(&g_stateLock);
    localSlotCount = g_deviceSlotCount;
    for (int i = 0; i < MAX_DEVICE_SLOTS; i++)
        lstrcpynW(localDevIds[i], g_cachedDevId[i], 512);
    LeaveCriticalSection(&g_stateLock);
    BOOL reportedMute = FALSE;
    bool muteKnown = false;
    if (g_pEndpointVol && SUCCEEDED(g_pEndpointVol->GetMute(&reportedMute))) {
        muteKnown = true;
    } else {
        muteKnown = GetEndpointMute(nullptr, &reportedMute);
    }
    localMuted = muteKnown && reportedMute;

    WCHAR currentDev[256] = L"Unknown Device";
    WCHAR currentId[512]  = {};
    int   currentVolume   = -1;     // -1 sentinel = query failed; omit from tooltip

    // Fast path: read scalar + dB from the cached endpoint pointer without re-doing
    // CoCreateInstance + Activate. Falls back to the slow per-call path if the
    // tray thread hasn't bound an endpoint yet (e.g., startup race).
    if (g_pEndpointVol) {
        float scalar = 0.0f;
        if (SUCCEEDED(g_pEndpointVol->GetMasterVolumeLevelScalar(&scalar))) {
            currentVolume = (int)(scalar * 100.0f + 0.5f);
            if (currentVolume < 0)   currentVolume = 0;
            if (currentVolume > 100) currentVolume = 100;
        }
    }

    // Slow path: still needed for the device name + ID. Always run this block.
    // Reuse g_notifEnum (already exists on the tray thread) instead of creating a
    // fresh enumerator every call. Fall back to CoCreateInstance if not yet initialized.
    IMMDeviceEnumerator* pEnum     = g_notifEnum;
    bool                 enumOwner = false;
    if (!pEnum) {
        if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                       __uuidof(IMMDeviceEnumerator), (void**)&pEnum)))
            enumOwner = true;
    }
    if (pEnum) {
        IMMDevice* pDev = nullptr;
        if (SUCCEEDED(pEnum->GetDefaultAudioEndpoint(eRender, eMultimedia, &pDev))) {
            LPWSTR pId = nullptr;
            if (SUCCEEDED(pDev->GetId(&pId))) {
                lstrcpynW(currentId, pId, 512);
                CoTaskMemFree(pId);
            }
            IPropertyStore* pStore = nullptr;
            if (SUCCEEDED(pDev->OpenPropertyStore(STGM_READ, &pStore))) {
                PROPVARIANT v; PropVariantInit(&v);
                if (SUCCEEDED(pStore->GetValue(PKEY_Device_FriendlyName, &v)) && v.pwszVal)
                    lstrcpynW(currentDev, v.pwszVal, 256);
                PropVariantClear(&v);
                pStore->Release();
            }
            // Fallback: if the cached endpoint wasn't bound yet, query volume inline.
            if (currentVolume < 0) {
                IAudioEndpointVolume* pVol = nullptr;
                if (SUCCEEDED(pDev->Activate(__uuidof(IAudioEndpointVolume), CLSCTX_ALL,
                                             nullptr, (void**)&pVol))) {
                    float scalar = 0.0f;
                    if (SUCCEEDED(pVol->GetMasterVolumeLevelScalar(&scalar))) {
                        currentVolume = (int)(scalar * 100.0f + 0.5f);
                        if (currentVolume < 0)   currentVolume = 0;
                        if (currentVolume > 100) currentVolume = 100;
                    }
                    pVol->Release();
                }
            }
            pDev->Release();
        }
        if (enumOwner) pEnum->Release();
    }

    HICON currentIcon = g_iconDev[0];
    for (int i = 0; i < localSlotCount; i++) {
        if (localDevIds[i][0] != L'\0' && wcscmp(currentId, localDevIds[i]) == 0) {
            currentIcon = g_iconDev[i];
            break;
        }
    }

    // Count configured slots from local snapshot
    int configuredCount = 0;
    for (int i = 0; i < localSlotCount; i++)
        if (localDevIds[i][0] != L'\0') configuredCount++;

    // Battery snapshot (written by the battery thread).
    BatteryReading batt;
    EnterCriticalSection(&g_batteryLock);
    batt = g_battery;
    LeaveCriticalSection(&g_batteryLock);
    LONG battStyle = InterlockedOr(&g_batteryIndicator, 0);
    if (battStyle == BATT_IND_OFF) batt = BatteryReading{};
    // One number for everything that changes the battery part of the tray icon.
    int battSig = !batt.found ? -1 : !batt.connected ? -2 :
                  (batt.percent * 2 + (batt.charging ? 1 : 0)) * 8 + (int)battStyle;

    // s_lastDev / s_lastIcon / s_lastMuted / s_lastVolume are file-scope to allow external reset.
    if (!isAdd &&
        wcscmp(currentDev, s_lastDev) == 0 &&
        currentIcon == s_lastIcon &&
        s_lastMuted == localMuted && s_lastMuteKnown == muteKnown &&
        s_lastVolume == currentVolume &&
        s_lastBattSig == battSig)
    {
        RefreshTrayIconRect();
        return;
    }
    lstrcpyW(s_lastDev, currentDev);
    s_lastIcon   = currentIcon;
    s_lastMuted  = localMuted;
    s_lastMuteKnown = muteKnown;
    s_lastVolume = currentVolume;
    s_lastBattSig = battSig;

    NOTIFYICONDATAW nid = {sizeof(nid)};
    nid.hWnd             = hWnd;
    nid.uID              = TRAY_ICON_ID;
    // NIF_SHOWTIP is required under NOTIFYICON_VERSION_4 — without it the shell
    // assumes the app draws its own tooltip and the standard one never appears on hover.
    nid.uFlags           = NIF_MESSAGE | NIF_TIP | NIF_SHOWTIP | NIF_ICON | NIF_GUID;
    nid.guidItem         = AUDIOSWAP_TRAY_GUID;
    nid.uCallbackMessage = WM_TRAY_CALLBACK;

    if (configuredCount < 2)
        swprintf_s(nid.szTip, ARRAYSIZE(nid.szTip), L"AudioSwap Plus: Right-click to configure");
    else if (localMuted && currentVolume >= 0)
        swprintf_s(nid.szTip, ARRAYSIZE(nid.szTip), L"Audio: %.80s (%d%%, Muted)",
                   currentDev, currentVolume);
    else if (localMuted)
        swprintf_s(nid.szTip, ARRAYSIZE(nid.szTip), L"Audio: %.100s (Muted)", currentDev);
    else if (!muteKnown && currentVolume >= 0)
        swprintf_s(nid.szTip, ARRAYSIZE(nid.szTip), L"Audio: %.80s (%d%%, mute unknown)",
                   currentDev, currentVolume);
    else if (!muteKnown)
        swprintf_s(nid.szTip, ARRAYSIZE(nid.szTip), L"Audio: %.90s (mute unknown)", currentDev);
    else if (currentVolume >= 0)
        swprintf_s(nid.szTip, ARRAYSIZE(nid.szTip), L"Audio: %.90s (%d%%)",
                   currentDev, currentVolume);
    else
        swprintf_s(nid.szTip, ARRAYSIZE(nid.szTip), L"Audio: %.110s", currentDev);

    // Battery line in the tooltip (szTip allows line breaks; truncated if long).
    if (batt.found) {
        WCHAR battLine[48];
        if (!batt.connected)
            swprintf_s(battLine, L"\nBattery: headset off");
        else if (batt.percent >= 0)
            swprintf_s(battLine, L"\nBattery: %d%%%s", batt.percent,
                       batt.charging ? L" (charging)" : L"");
        else
            battLine[0] = L'\0';
        wcsncat_s(nid.szTip, ARRAYSIZE(nid.szTip), battLine, _TRUNCATE);
    }

    // Muted: the output's dot is replaced by a red cross.
    // Volume badge: hidden at the output's "usual" volume, where only the dot
    // (or cross) is shown full size: 60% for outputs whose name contains
    // "Headset" (any case), 100% for everything else.
    HICON hCross = localMuted ? CreateCrossIcon(kMutedCrossColor, 32) : nullptr;
    HICON baseIcon = hCross ? hCross : currentIcon;
    bool isHeadset = false;
    {
        std::wstring lowerName = currentDev;
        for (auto& ch : lowerName) ch = (WCHAR)towlower(ch);
        isHeadset = lowerName.find(L"headset") != std::wstring::npos;
    }
    const int hiddenVolume = isHeadset ? 60 : 100;
    bool volumeBadge = InterlockedOr(&g_showVolumeBadge, 0) &&
                       currentVolume >= 0 && currentVolume != hiddenVolume;
    HICON hOverlay = volumeBadge ?
        CreateVolumeBadgeIcon(baseIcon, currentVolume, false) : nullptr;
    // While the volume number is visible, the battery is shown in the tooltip
    // only, so the two numbers never cover the dot together.
    HICON hBattIcon = (!volumeBadge && batt.found && batt.connected && batt.percent >= 0) ?
        CreateBatteryOverlayIcon(hOverlay ? hOverlay : baseIcon, batt.percent,
                                 batt.charging, battStyle, volumeBadge) :
        nullptr;
    nid.hIcon = hBattIcon ? hBattIcon : (hOverlay ? hOverlay : baseIcon);
    BOOL res = Shell_NotifyIconW(isAdd ? NIM_ADD : NIM_MODIFY, &nid);
    if (!res && !isAdd) {
        // Explorer or taskbar may have recreated the tray without TaskbarCreated broadcast
        if (Shell_NotifyIconW(NIM_ADD, &nid)) {
            NOTIFYICONDATAW nidVer = {sizeof(nidVer)};
            nidVer.hWnd      = hWnd;
            nidVer.uID       = TRAY_ICON_ID;
            nidVer.uFlags    = NIF_GUID;
            nidVer.guidItem  = AUDIOSWAP_TRAY_GUID;
            nidVer.uVersion  = NOTIFYICON_VERSION_4;
            Shell_NotifyIconW(NIM_SETVERSION, &nidVer);
            res = TRUE;
        }
    }
    if (hBattIcon) { DestroyIcon(hBattIcon); }
    if (hOverlay) { DestroyIcon(hOverlay); }
    if (hCross) { DestroyIcon(hCross); }

    if (isAdd && res) {
        NOTIFYICONDATAW nidVer = {sizeof(nidVer)};
        nidVer.hWnd      = hWnd;
        nidVer.uID       = TRAY_ICON_ID;
        nidVer.uFlags    = NIF_GUID;
        nidVer.guidItem  = AUDIOSWAP_TRAY_GUID;
        nidVer.uVersion  = NOTIFYICON_VERSION_4;
        Shell_NotifyIconW(NIM_SETVERSION, &nidVer);
    }

    if (!res) {
        // Clear cached state so the next tick or event retries icon registration
        s_lastIcon = nullptr;
        s_lastDev[0] = L'\0';
    }

    RefreshTrayIconRect();
}

// ─── Audio cycling ────────────────────────────────────────────────────────────

BOOL CycleAudioDevice(int direction) {
    // Snapshot shared device data under lock before any COM calls.
    WCHAR localIds[MAX_DEVICE_SLOTS][512] = {};
    int   localCount;

    EnterCriticalSection(&g_stateLock);
    localCount = g_deviceSlotCount;
    for (int i = 0; i < MAX_DEVICE_SLOTS; i++)
        lstrcpynW(localIds[i], g_cachedDevId[i], 512);
    LeaveCriticalSection(&g_stateLock);

    int configuredCount = 0;
    for (int i = 0; i < localCount; i++)
        if (localIds[i][0] != L'\0') configuredCount++;
    if (configuredCount < 2) return FALSE;

    HRESULT comHr = CoInitialize(nullptr);
    if (FAILED(comHr) && comHr != RPC_E_CHANGED_MODE) return FALSE;

    HWND hwnd = (HWND)InterlockedCompareExchangePointer((PVOID*)&g_trayHwnd, nullptr, nullptr);

    IMMDeviceEnumerator* pEnum = nullptr;
    if (FAILED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                __uuidof(IMMDeviceEnumerator), (void**)&pEnum))) {
        if (SUCCEEDED(comHr)) { CoUninitialize(); } return FALSE;
    }

    WCHAR currentId[512] = {};
    IMMDevice* pDefault = nullptr;
    if (SUCCEEDED(pEnum->GetDefaultAudioEndpoint(eRender, eMultimedia, &pDefault))) {
        LPWSTR pId = nullptr;
        if (SUCCEEDED(pDefault->GetId(&pId))) {
            lstrcpynW(currentId, pId, 512);
            CoTaskMemFree(pId);
        }
        pDefault->Release();
    }

    int currentSlot = -1;
    for (int i = 0; i < localCount; i++) {
        if (localIds[i][0] != L'\0' && wcscmp(currentId, localIds[i]) == 0) {
            currentSlot = i; break;
        }
    }

    int startSlot = (currentSlot >= 0) ? currentSlot : (localCount - 1);
    int validSlot = -1;

    for (int tries = 1; tries <= localCount; tries++) {
        int candidate = ((startSlot + tries * direction) % localCount + localCount) % localCount;
        if (IsDeviceActive(pEnum, localIds[candidate])) {
            validSlot = candidate; break;
        }
    }

    if (validSlot == -1) {
        pEnum->Release(); if (SUCCEEDED(comHr)) { CoUninitialize(); } return FALSE;
    }

    bool keepGlobalMuted = false;
    if (InterlockedOr(&g_persistentMute, 0)) {
        EnterCriticalSection(&g_stateLock);
        keepGlobalMuted = g_isMutedByUs;
        LeaveCriticalSection(&g_stateLock);
    }
    if (keepGlobalMuted) {
        BOOL targetMuted = FALSE;
        if (!GetEndpointMute(localIds[validSlot], &targetMuted) ||
            (!targetMuted && !ApplyMute(localIds[validSlot], TRUE))) {
            pEnum->Release();
            if (SUCCEEDED(comHr)) CoUninitialize();
            return FALSE;
        }
        if (!targetMuted) TrackOwnedMute(localIds[validSlot]);
    } else if (InterlockedOr(&g_persistentMute, 0)) {
        // Persistent mute is enabled, but output is currently UNMUTED.
        // Ensure the target endpoint is unmuted before switching so it plays sound immediately.
        BOOL targetMuted = FALSE;
        if (GetEndpointMute(localIds[validSlot], &targetMuted) && targetMuted) {
            ApplyMute(localIds[validSlot], FALSE);
            UntrackOwnedMute(localIds[validSlot]);
        }
    }

    HRESULT consoleHr = E_FAIL, multimediaHr = E_FAIL, communicationsHr = E_FAIL;
    IPolicyConfig* pPolicyConfig = nullptr;
    HRESULT policyHr = CoCreateInstance(CLSID_CPolicyConfigClient, nullptr, CLSCTX_ALL,
                                        IID_IPolicyConfig_Win10_11, (void**)&pPolicyConfig);
    if (SUCCEEDED(policyHr) && pPolicyConfig) {
        consoleHr = pPolicyConfig->SetDefaultEndpoint(localIds[validSlot], eConsole);
        multimediaHr = pPolicyConfig->SetDefaultEndpoint(localIds[validSlot], eMultimedia);
        communicationsHr = pPolicyConfig->SetDefaultEndpoint(localIds[validSlot], eCommunications);
        pPolicyConfig->Release();
    }
    pEnum->Release();

    WCHAR actualId[512] = {};
    BOOL actualMuted = FALSE;
    bool confirmed = GetEndpointMute(nullptr, &actualMuted, actualId, ARRAYSIZE(actualId)) &&
                     wcscmp(actualId, localIds[validSlot]) == 0;
    BOOL muteComplete = TRUE;
    if (keepGlobalMuted) {
        muteComplete = ApplyMuteAll(TRUE);
    } else {
        RestoreMute();
    }
    if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_UPDATE_TRAY_STATE, 0, 0);
    bool success = SUCCEEDED(consoleHr) && SUCCEEDED(multimediaHr) &&
                   SUCCEEDED(communicationsHr) && confirmed && muteComplete &&
                   (!keepGlobalMuted || actualMuted);
    if (!success)
        Wh_Log(L"Audio endpoint switch incomplete: roles 0x%08X/0x%08X/0x%08X, confirmed=%d, mute=%d",
               consoleHr, multimediaHr, communicationsHr, confirmed, muteComplete);
    if (SUCCEEDED(comHr)) CoUninitialize();
    return success ? TRUE : FALSE;
}

// ─── Context menu ─────────────────────────────────────────────────────────────

static bool IsSystemDarkMode() {
    DWORD value = 1, size = sizeof(value);
    RegGetValueW(HKEY_CURRENT_USER,
        L"Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize",
        L"AppsUseLightTheme", RRF_RT_REG_DWORD, nullptr, &value, &size);
    return value == 0;
}

static void ApplyContextMenuTheme(HWND hWnd, bool dark) {
    HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
    if (!ux) return;
    using Fn135 = int(WINAPI*)(int);
    using Fn133 = bool(WINAPI*)(HWND, bool);
    using Fn136 = void(WINAPI*)();
    if (auto f = (Fn135)GetProcAddress(ux, MAKEINTRESOURCEA(135))) f(dark ? 2 : 0);
    if (auto f = (Fn133)GetProcAddress(ux, MAKEINTRESOURCEA(133))) f(hWnd, dark);
    if (auto f = (Fn136)GetProcAddress(ux, MAKEINTRESOURCEA(136))) f();
}

void BuildAndShowContextMenu(HWND hWnd) {
    HMENU hMenu = CreatePopupMenu();

    AppendMenuW(hMenu, MF_STRING, MENU_OPEN_SETTINGS,  L"Mod Settings...");
    AppendMenuW(hMenu, MF_STRING, MENU_SOUND_SETTINGS, L"Playback Settings...");
    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);

    MENUITEMINFOW miiWH = {sizeof(miiWH)};
    miiWH.fMask      = MIIM_ID | MIIM_STRING | MIIM_BITMAP;
    miiWH.wID        = MENU_OPEN_WINDHAWK;
    miiWH.dwTypeData = (LPWSTR)L"Open WindHawk";
    miiWH.hbmpItem   = g_hWindHawkBmp;
    InsertMenuItemW(hMenu, (UINT)-1, TRUE, &miiWH);

    POINT pt; GetCursorPos(&pt);
    bool dark = IsSystemDarkMode();
    ApplyContextMenuTheme(hWnd, dark);
    SetForegroundWindow(hWnd);
    int cmd = TrackPopupMenu(hMenu,
        TPM_RETURNCMD | TPM_RIGHTBUTTON | TPM_BOTTOMALIGN | TPM_RIGHTALIGN,
        pt.x, pt.y, 0, hWnd, nullptr);
    PostMessageW(hWnd, WM_NULL, 0, 0);
    DestroyMenu(hMenu);

    if (cmd == MENU_OPEN_SETTINGS) {
        HWND hDash = (HWND)InterlockedCompareExchangePointer(
            (volatile PVOID*)&g_dashboardHwnd, nullptr, nullptr);
        if (hDash && IsWindow(hDash)) {
            PostMessageW(hDash, WM_ACTIVATE_DASHBOARD, 0, 0);
        } else {
            HANDLE h = AudioSwapGui::LaunchDashboard(hWnd);
            if (h) {
                if (g_guiThread) CloseHandle(g_guiThread);
                g_guiThread = h;
            }
        }
    } else if (cmd == MENU_SOUND_SETTINGS) {
        ShellExecuteW(nullptr, L"open", L"control.exe", L"mmsys.cpl,,0", nullptr, SW_SHOWNORMAL);
    } else if (cmd == MENU_OPEN_WINDHAWK) {
        SHELLEXECUTEINFOW sei = {sizeof(sei)};
        sei.lpFile = g_windhawkPath;
        sei.nShow  = SW_SHOWNORMAL;
        ShellExecuteExW(&sei);
    }
}

// ─── Worker thread ────────────────────────────────────────────────────────────

DWORD WINAPI WorkerThreadProc(LPVOID lpParam) {
    int direction = static_cast<int>(reinterpret_cast<LONG_PTR>(lpParam));
    if (CycleAudioDevice(direction)) {
        HWND hwnd = (HWND)InterlockedCompareExchangePointer((PVOID*)&g_trayHwnd, nullptr, nullptr);
        if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_UPDATE_TRAY_STATE, 0, 0);
    }
    InterlockedExchange(&g_isProcessingClick, 0);
    return 0;
}

static void SpawnCycleThread(int direction) {
    if (g_workerThread) {
        WaitForSingleObject(g_workerThread, 3000);
        CloseHandle(g_workerThread);
        g_workerThread = nullptr;
    }
    g_workerThread = CreateThread(nullptr, 0, WorkerThreadProc,
                                  reinterpret_cast<LPVOID>(static_cast<LONG_PTR>(direction)),
                                  0, nullptr);
    // If CreateThread fails the worker never resets the lock — do it here.
    if (!g_workerThread) InterlockedExchange(&g_isProcessingClick, 0);
}

// ─── Priority device routing ──────────────────────────────────────────────────

static void HandlePriorityDeviceConnected(HWND hWnd, const WCHAR* devId) {
    if (!devId || !devId[0]) return;

    // Query friendly name of the newly connected device
    WCHAR activeFriendlyName[256] = {};
    IMMDeviceEnumerator* pEnum = nullptr;
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                   __uuidof(IMMDeviceEnumerator), (void**)&pEnum))) {
        IMMDevice* pDev = nullptr;
        if (SUCCEEDED(pEnum->GetDevice(devId, &pDev))) {
            IPropertyStore* pStore = nullptr;
            if (SUCCEEDED(pDev->OpenPropertyStore(STGM_READ, &pStore))) {
                PROPVARIANT v; PropVariantInit(&v);
                if (SUCCEEDED(pStore->GetValue(PKEY_Device_FriendlyName, &v)) && v.pwszVal) {
                    lstrcpynW(activeFriendlyName, v.pwszVal, 256);
                }
                PropVariantClear(&v);
                pStore->Release();
            }
            pDev->Release();
        }
    }

    bool slotUpdated = false;
    int updateSlotIdx = -1;
    WCHAR updateDevId[512] = {};
    WCHAR updateDevName[256] = {};

    WCHAR snapIds[MAX_DEVICE_SLOTS][512] = {};
    WCHAR snapNames[MAX_DEVICE_SLOTS][256] = {};
    int slotCount = 0;
    int exactMatch = -1;

    EnterCriticalSection(&g_stateLock);
    slotCount = g_deviceSlotCount;
    for (int s = 0; s < slotCount; s++) {
        lstrcpynW(snapIds[s], g_cachedDevId[s], 512);
        lstrcpynW(snapNames[s], g_cachedDevName[s], 256);
        if (snapIds[s][0] && wcscmp(snapIds[s], devId) == 0) {
            exactMatch = s;
        }
    }

    if (exactMatch >= 0) {
        if (activeFriendlyName[0] && wcscmp(g_cachedDevName[exactMatch], activeFriendlyName) != 0) {
            lstrcpynW(g_cachedDevName[exactMatch], activeFriendlyName, 256);
            updateSlotIdx = exactMatch;
            lstrcpynW(updateDevName, activeFriendlyName, 256);
        }
        slotUpdated = true;
        LeaveCriticalSection(&g_stateLock);
    } else {
        LeaveCriticalSection(&g_stateLock);

        if (activeFriendlyName[0]) {
            // Name rematch fallback: only if the slot's stored ID is inactive and matches uniquely.
            // (devId is already known not to be in use because exactMatch < 0).
            int matchIdx = -1;
            int matchCount = 0;
            for (int s = 0; s < slotCount; s++) {
                if (snapNames[s][0] && wcscmp(snapNames[s], activeFriendlyName) == 0) {
                    if (!pEnum || !IsDeviceActive(pEnum, snapIds[s])) {
                        matchCount++;
                        matchIdx = s;
                    }
                }
            }
            if (matchCount == 1 && matchIdx >= 0) {
                EnterCriticalSection(&g_stateLock);
                lstrcpynW(g_cachedDevId[matchIdx], devId, 512);
                lstrcpynW(g_cachedDevName[matchIdx], activeFriendlyName, 256);
                LeaveCriticalSection(&g_stateLock);

                updateSlotIdx = matchIdx;
                lstrcpynW(updateDevId, devId, 512);
                lstrcpynW(updateDevName, activeFriendlyName, 256);
                slotUpdated = true;
            }
        }
    }

    if (pEnum) pEnum->Release();

    if (updateSlotIdx >= 0) {
        if (updateDevId[0]) {
            WCHAR kId[32];
            swprintf_s(kId, L"Device%dId", updateSlotIdx + 1);
            Wh_SetStringValue(kId, updateDevId);
        }
        if (updateDevName[0]) {
            WCHAR kNm[32];
            swprintf_s(kNm, L"Device%dName", updateSlotIdx + 1);
            Wh_SetStringValue(kNm, updateDevName);
        }
    }

    if (slotUpdated) {
        PostMessageW(hWnd, WM_UPDATE_TRAY_STATE, 0, 0);
    }

    // Snapshot all shared state under the lock before doing priority list work.
    EnterCriticalSection(&g_stateLock);
    int priorityCount = g_priorityCount;
    WCHAR localPrio[MAX_DEVICE_SLOTS][512] = {};
    for (int i = 0; i < priorityCount; i++)
        lstrcpynW(localPrio[i], g_priorityDevIds[i], 512);
    WCHAR localIds[MAX_DEVICE_SLOTS][512] = {};
    for (int i = 0; i < slotCount; i++)
        lstrcpynW(localIds[i], g_cachedDevId[i], 512);
    LeaveCriticalSection(&g_stateLock);

    if (priorityCount == 0) return;

    // Find rank of the newly connected device in the priority list.
    int newRank = -1;
    for (int i = 0; i < priorityCount; i++) {
        if (localPrio[i][0] && wcscmp(localPrio[i], devId) == 0) {
            newRank = i; break;
        }
    }
    if (newRank < 0) return;  // not in the priority list

    // Find the slot currently occupied by the lowest-priority (highest index) device.
    int worstSlot = -1, worstRank = -1;
    for (int s = 0; s < slotCount; s++) {
        int rank = INT_MAX;
        for (int p = 0; p < priorityCount; p++) {
            if (localPrio[p][0] && wcscmp(localPrio[p], localIds[s]) == 0) {
                rank = p; break;
            }
        }
        if (rank > worstRank) { worstRank = rank; worstSlot = s; }
    }

    if (worstSlot < 0 || worstRank <= newRank) return;  // new device is not higher priority

    // Replace the worst slot with the new priority device.
    WCHAR kId[32], kNm[32];
    swprintf_s(kId, L"Device%dId",   worstSlot + 1);
    swprintf_s(kNm, L"Device%dName", worstSlot + 1);
    Wh_SetStringValue(kId, devId);
    Wh_SetStringValue(kNm, activeFriendlyName[0] ? activeFriendlyName : L"");

    EnterCriticalSection(&g_stateLock);
    lstrcpynW(g_cachedDevId[worstSlot],   devId, 512);
    lstrcpynW(g_cachedDevName[worstSlot], activeFriendlyName, 256);
    LeaveCriticalSection(&g_stateLock);

    PostMessageW(hWnd, WM_RELOAD_ALL, 0, 0);
}

// ─── Tray window ──────────────────────────────────────────────────────────────


LRESULT CALLBACK TrayWndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_TRAY_CALLBACK) {
        UINT event = LOWORD(lParam);  // NOTIFYICON_VERSION_4: event in LOWORD(lParam)

        if (event == WM_MOUSEMOVE) {
            POINT pt = { (short)LOWORD(wParam), (short)HIWORD(wParam) };
            if (!PtInRect(&g_trayIconRect, pt)) {
                RefreshTrayIconRect();
            }
        } else if (event == WM_RBUTTONUP || event == WM_CONTEXTMENU) {
            // Right-click — opens settings menu.
            // v4 sends WM_CONTEXTMENU; pre-v4 sends WM_RBUTTONUP.
            BuildAndShowContextMenu(hWnd);

        } else if (event == WM_LBUTTONUP || event == NIN_SELECT ||
                   event == NIN_KEYSELECT) {
            // Left-click: debounced forward cycle (the only swap mode).
            // v4 sends NIN_SELECT (or NIN_KEYSELECT for keyboard); pre-v4 sends WM_LBUTTONUP.
            if (InterlockedExchange(&g_isProcessingClick, 1) == 0) {
                DWORD now = GetTickCount();
                if (now - g_lastClickTime > CLICK_DEBOUNCE_MS) {
                    g_lastClickTime = now;
                    SpawnCycleThread(1);
                } else {
                    InterlockedExchange(&g_isProcessingClick, 0);
                }
            }

        } else if (event == WM_MBUTTONUP) {
            // Middle-click: instant mute / unmute of the current output (replaces
            // AudioSwap's volume slider popup). Persistent Mute applies.
            DWORD now = GetTickCount();
            if (now - g_lastMiddleClickTime > CLICK_DEBOUNCE_MS) {
                g_lastMiddleClickTime = now;
                ToggleMuteCurrentDevice();
                PostMessageW(hWnd, WM_UPDATE_TRAY_STATE, 0, 0);
            }
        }

    } else if (msg == WM_INPUT) {
        UINT sz = 0;
        GetRawInputData((HRAWINPUT)lParam, RID_INPUT, nullptr, &sz, sizeof(RAWINPUTHEADER));
        if (sz > 0) {
            std::vector<BYTE> buf(sz);
            if (GetRawInputData((HRAWINPUT)lParam, RID_INPUT, buf.data(), &sz,
                                sizeof(RAWINPUTHEADER)) == sz) {
                auto* raw = reinterpret_cast<RAWINPUT*>(buf.data());
                if (raw->header.dwType == RIM_TYPEMOUSE &&
                    (raw->data.mouse.usButtonFlags & RI_MOUSE_WHEEL)) {
                    POINT pt; GetCursorPos(&pt);
                    if (PtInRect(&g_trayIconRect, pt)) {
                        short delta = (short)raw->data.mouse.usButtonData;
                        int dir = (delta > 0) ? 1 : -1;
                        // Scroll over the icon always changes the volume.
                        if (g_pEndpointVol) {
                            float scalar = 0.0f;
                            if (SUCCEEDED(g_pEndpointVol->GetMasterVolumeLevelScalar(&scalar))) {
                                // Steps of 10%, snapped to multiples of 10:
                                // 37 -> up 40 / down 30, 40 -> up 50 / down 30.
                                int pct = (int)(scalar * 100.0f + 0.5f);
                                int next = dir > 0 ? (pct / 10 + 1) * 10
                                                   : ((pct + 9) / 10 - 1) * 10;
                                next = std::max(0, std::min(100, next));
                                scalar = next / 100.0f;
                                BOOL wasMuted = FALSE;
                                if (SUCCEEDED(g_pEndpointVol->GetMute(&wasMuted)) && wasMuted && scalar > 0.0f) {
                                    g_pEndpointVol->SetMute(FALSE, nullptr);
                                }
                                g_pEndpointVol->SetMasterVolumeLevelScalar(scalar, nullptr);
                                PostMessageW(hWnd, WM_UPDATE_TRAY_STATE, 0, 0);
                            }
                        }
                    }
                }
            }
        }
        return DefWindowProcW(hWnd, msg, wParam, lParam);

    } else if (msg == WM_TIMER) {
        if (wParam == TRAY_RECT_INIT_TIMER) {
            RefreshTrayIconRect();
        } else if (wParam == TRAY_WATCHDOG_TIMER) {
            NOTIFYICONIDENTIFIER nii = {sizeof(nii)};
            nii.guidItem = AUDIOSWAP_TRAY_GUID;
            RECT rc = {};
            if (FAILED(Shell_NotifyIconGetRect(&nii, &rc)) || rc.right <= rc.left) {
                // Icon was lost or explorer restarted silently — re-add it
                UpdateTrayTip(hWnd, TRUE);
            }
        }
        return 0;

    } else if (msg == WM_UPDATE_TRAY_STATE || msg == WM_BATTERY_UPDATED) {
        UpdateTrayTip(hWnd, FALSE);

    } else if (msg == WM_EXTERNAL_MUTE) {
        if ((LONG)wParam == g_bindingGeneration && g_boundRenderId[0]) {
            UntrackOwnedMute(g_boundRenderId);
            bool isMutedNow = (lParam != 0);
            bool persistent = (InterlockedOr(&g_persistentMute, 0) != 0);
            EnterCriticalSection(&g_stateLock);
            if (wcscmp(g_mutedDeviceId, g_boundRenderId) == 0 || persistent) {
                g_isMutedByUs = false;
                g_mutedDeviceId[0] = L'\0';
            }
            LeaveCriticalSection(&g_stateLock);
            if (persistent && !isMutedNow) {
                RestoreMute();
            }
        }

    } else if (msg == WM_UPDATE_HOOK_STATE) {
        RAWINPUTDEVICE rid_remove = { 1, 2, RIDEV_REMOVE, nullptr };
        RegisterRawInputDevices(&rid_remove, 1, sizeof(rid_remove));
        RAWINPUTDEVICE rid = { 1, 2, RIDEV_INPUTSINK, hWnd };
        RegisterRawInputDevices(&rid, 1, sizeof(rid));

    } else if (msg == WM_RELOAD_ICONS) {
        // Run icon reload on tray thread to eliminate cross-thread handle race.
        // (AudioSwap opened an .ico file picker here; colors are picked in the
        // settings window instead.)
        LoadUserIconsAndSettings();
        PostMessageW(hWnd, WM_UPDATE_TRAY_STATE, 0, 0);

    } else if (msg == WM_PRIORITY_DEVICE_ACTIVE) {
        WCHAR* devId = reinterpret_cast<WCHAR*>(lParam);
        if (devId) {
            HandlePriorityDeviceConnected(hWnd, devId);
            delete[] devId;
        }

    } else if (msg == g_taskbarCreatedMsg && g_taskbarCreatedMsg != 0) {
        UpdateTrayTip(hWnd, TRUE);  // re-add icon after explorer restart
        RefreshTrayIconRect();      // re-acquire icon screen rect after explorer restart

    } else if (msg == WM_REBIND_VOLUME_CALLBACK) {
        // Default device changed — re-bind to new endpoint.
        // No mute logic needed here: persistent mute already mutes ALL devices globally,
        // and per-device mute stays on its original device by ID.
        UnbindEndpointVolume();
        BindEndpointVolume();

    } else if (msg == WM_RELOAD_ALL) {
        // Full reload triggered by the settings dashboard after Save and Apply.
        // Picks up new device assignments, icon choices, device count, swap mode, and priority list.
        {
            WCHAR pmBuf[8] = {};
            InterlockedExchange(&g_persistentMute, (Wh_GetStringValue(L"persistentMute", pmBuf, 8) && pmBuf[0] == L'1') ? TRUE : FALSE);
        }
        LoadDeviceSelections();
        LoadPriorityList();
        LoadUserIconsAndSettings();
        s_lastIcon = nullptr;  // icon handles were recreated; force UpdateTrayTip to refresh
        UpdateTrayTip(hWnd, FALSE);
        PostMessageW(hWnd, WM_UPDATE_HOOK_STATE, 0, 0);

    } else if (msg == WM_CLOSE) {
        // Orderly shutdown: remove tray icon, then destroy window.
        KillTimer(hWnd, TRAY_RECT_INIT_TIMER);
        KillTimer(hWnd, TRAY_WATCHDOG_TIMER);
        NOTIFYICONDATAW nid = {sizeof(nid)};
        nid.hWnd     = hWnd;
        nid.uID      = TRAY_ICON_ID;
        nid.uFlags   = NIF_GUID;
        nid.guidItem = AUDIOSWAP_TRAY_GUID;
        Shell_NotifyIconW(NIM_DELETE, &nid);
        DestroyWindow(hWnd);
        return 0;

    } else if (msg == WM_DESTROY) {
        InterlockedExchangePointer((PVOID*)&g_trayHwnd, nullptr);  // prevent IMMNotificationClient callbacks from posting
        PostQuitMessage(0);
    }
    return DefWindowProcW(hWnd, msg, wParam, lParam);
}

// ─── Tray thread ──────────────────────────────────────────────────────────────

DWORD WINAPI TrayThreadProc(LPVOID) {
    HRESULT hrCo = CoInitialize(nullptr);
    if (FAILED(hrCo) && hrCo != RPC_E_CHANGED_MODE) {
        Wh_Log(L"TrayThread: CoInitialize failed (0x%X)", hrCo);
        return 1;
    }
    g_taskbarCreatedMsg = RegisterWindowMessageW(L"TaskbarCreated");

    WNDCLASSW wc = {};
    wc.lpfnWndProc   = TrayWndProc;
    wc.hInstance     = g_hInstance;
    wc.lpszClassName = L"AudioSwapPlusDotsWindowClass";
    RegisterClassW(&wc);

    // WS_EX_TOOLWINDOW: hidden popup window that Shell_NotifyIconW can track properly.
    // AudioSwap used HWND_MESSAGE originally, but message-only windows can lose their
    // tray icon after reboot because the shell cannot reliably associate the icon with
    // the window across session boundaries.
    HWND hTrayWnd = CreateWindowExW(
        WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE,
        wc.lpszClassName, L"Audio Switcher",
        WS_POPUP,
        0, 0, 1, 1,
        nullptr, nullptr, g_hInstance, nullptr
    );
    InterlockedExchangePointer((PVOID*)&g_trayHwnd, hTrayWnd);
    if (!hTrayWnd) {
        if (SUCCEEDED(hrCo)) CoUninitialize();
        return 1;
    }

    // Set AUMID for proper taskbar grouping
    {
        wchar_t aumid[] = L"Windhawk.AudioSwapPlusDots";
        PROPVARIANT pvAumid = {};
        pvAumid.vt = VT_LPWSTR;
        pvAumid.pwszVal = aumid;
        IPropertyStore* pps = nullptr;
        if (SUCCEEDED(SHGetPropertyStoreForWindow(g_trayHwnd, IID_PPV_ARGS(&pps)))) {
            if (SUCCEEDED(pps->SetValue(PKEY_AppUserModel_ID, pvAumid))) {
                pps->Commit();
            }
            pps->Release();
        }
    }

    // Register for instant device-change notifications.
    if (SUCCEEDED(CoCreateInstance(__uuidof(MMDeviceEnumerator), nullptr, CLSCTX_ALL,
                                   __uuidof(IMMDeviceEnumerator), (void**)&g_notifEnum))) {
        g_deviceNotifier = new AudioDeviceNotifier();
        g_notifEnum->RegisterEndpointNotificationCallback(g_deviceNotifier);
        BindEndpointVolume();
    }
    // Register Raw Input for scroll over the tray icon (bypasses WH_MOUSE_LL hook chain).
    // Always active: scrolling over the icon adjusts the volume.
    {
        RAWINPUTDEVICE rid = { 1, 2, RIDEV_INPUTSINK, g_trayHwnd };
        RegisterRawInputDevices(&rid, 1, sizeof(rid));
    }

    UpdateTrayTip(g_trayHwnd, TRUE);
    SetTimer(g_trayHwnd, TRAY_WATCHDOG_TIMER, 30000, nullptr);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) { DispatchMessageW(&msg); }

    // Unbind volume callback BEFORE unregistering the device-enumerator notifications,
    // so OnNotify cannot fire against a half-torn-down object.
    UnbindEndpointVolume();
    // Unregister notifications before releasing the enumerator.
    if (g_notifEnum && g_deviceNotifier) {
        g_notifEnum->UnregisterEndpointNotificationCallback(g_deviceNotifier);
        g_deviceNotifier->Release(); g_deviceNotifier = nullptr;
        g_notifEnum->Release();      g_notifEnum      = nullptr;
    }
    // Unregister Raw Input (harmless if not registered).
    {
        RAWINPUTDEVICE rid = { 1, 2, RIDEV_REMOVE, nullptr };
        RegisterRawInputDevices(&rid, 1, sizeof(rid));
    }
    if (SUCCEEDED(hrCo)) CoUninitialize();
    return 0;
}

// ─── Mod lifecycle ────────────────────────────────────────────────────────────

BOOL WhTool_ModInit() {
    Wh_Log(L"AudioSwap Plus Mod Init");
    InitializeCriticalSection(&g_stateLock);
    InitializeCriticalSection(&g_batteryLock);
    LoadBatterySettings();

    // Enable dark mode app-wide via uxtheme ordinal 135 (SetPreferredAppMode), with a
    // fall-back to ordinal 132 (AllowDarkModeForApp) on Win10 builds pre-1903. Graceful
    // no-op when neither ordinal exists. Affects context menus, dialogs, and STATIC
    // controls in the dashboard.
    {
        HMODULE ux = GetModuleHandleW(L"uxtheme.dll");
        if (ux) {
            using FnSetMode = void(WINAPI*)(int);
            using FnAllow   = bool(WINAPI*)(bool);
            if (auto f = (FnSetMode)GetProcAddress(ux, MAKEINTRESOURCEA(135))) {
                f(1);  // PreferredAppMode::AllowDark
            } else if (auto f = (FnAllow)GetProcAddress(ux, MAKEINTRESOURCEA(132))) {
                f(true);
            }
        }
    }

    g_hInstance = GetModuleHandleW(nullptr);
    switch (GetModuleFileNameW(nullptr, g_windhawkPath, ARRAYSIZE(g_windhawkPath))) {
        case 0:
        case ARRAYSIZE(g_windhawkPath):
            Wh_Log(L"GetModuleFileName failed");
            return FALSE;
    }

    // Build the full system32 path for ddores.dll.
    UINT sysLen = GetSystemDirectoryW(g_ddoresDllPath, MAX_PATH);
    if (sysLen > 0 && sysLen < MAX_PATH - 12)
        lstrcatW(g_ddoresDllPath, L"\\ddores.dll");
    else
        lstrcpyW(g_ddoresDllPath, L"ddores.dll");  // safe fallback

    // Load the Windhawk menu icon.
    int whIconIndices[] = {98, 94, 95, 6};
    for (int idx : whIconIndices) {
        ExtractIconExW(g_ddoresDllPath, idx, nullptr, &g_hWindHawkIcon, 1);
        if (g_hWindHawkIcon) break;
    }
    if (g_hWindHawkIcon) {
        ICONINFO ii = {};
        if (GetIconInfo(g_hWindHawkIcon, &ii)) {
            g_hWindHawkBmp = ii.hbmColor;
            if (!g_hWindHawkBmp) {
                g_hWindHawkBmp = ii.hbmMask;
            } else if (ii.hbmMask) {
                DeleteObject(ii.hbmMask);
            }
        }
    }

    // Legacy markers cannot prove ownership or prior state. Delete without changing audio.
    Wh_DeleteValue(L"MutedDeviceId");

    // Load persistent mute setting.
    {
        WCHAR pmBuf[8] = {};
        InterlockedExchange(&g_persistentMute, (Wh_GetStringValue(L"persistentMute", pmBuf, 8) && pmBuf[0] == L'1') ? TRUE : FALSE);
    }

    LoadUserIconsAndSettings();   // sets g_deviceSlotCount first
    LoadDeviceSelections();
    LoadPriorityList();
    g_trayThread = CreateThread(nullptr, 0, TrayThreadProc, nullptr, 0, nullptr);
    StartBatteryThread();
    return TRUE;
}

void WhTool_ModSettingsChanged() {
    RestoreMuteExternal();
    LoadDeviceSelections();
    LoadPriorityList();
    LoadBatterySettings();
    if (g_batteryWakeEvent) SetEvent(g_batteryWakeEvent);  // re-read with the new scope now
    HWND hwnd = (HWND)InterlockedCompareExchangePointer((PVOID*)&g_trayHwnd, nullptr, nullptr);
    if (hwnd && IsWindow(hwnd)) {
        PostMessageW(hwnd, WM_RELOAD_ICONS, 0, 0);
        PostMessageW(hwnd, WM_UPDATE_HOOK_STATE, 0, 0);
        PostMessageW(hwnd, WM_BATTERY_UPDATED, 0, 0);  // indicator style may have changed
    }
}

void WhTool_ModUninit() {
    Wh_Log(L"AudioSwap Plus Mod Uninit");
    RestoreMuteExternal();

    // Send WM_CLOSE so TrayWndProc can delete the tray icon
    // cleanly before DestroyWindow → PostQuitMessage exits the message loop.
    HWND hwnd = (HWND)InterlockedCompareExchangePointer((PVOID*)&g_trayHwnd, nullptr, nullptr);
    if (hwnd && IsWindow(hwnd)) PostMessageW(hwnd, WM_CLOSE, 0, 0);
    if (g_trayThread) {
        DWORD wr = WaitForSingleObject(g_trayThread, 3000);
        if (wr == WAIT_TIMEOUT) {
            Wh_Log(L"AudioSwap: tray thread did not exit within 3 s — leaking handle to avoid race");
        } else {
            CloseHandle(g_trayThread);
        }
        g_trayThread = nullptr;
    }
    // After the tray thread: it unregisters the device notifier, which is the
    // only other user of g_batteryWakeEvent.
    StopBatteryThread();
    if (g_guiThread) {
        // Ask the dashboard's message loop to quit, then wait for it.
        // PostThreadMessageW with WM_QUIT causes GetMessageW to return 0,
        // exiting the loop regardless of IsDialogMessageW.
        DWORD guiId = GetThreadId(g_guiThread);
        if (guiId) PostThreadMessageW(guiId, WM_QUIT, 0, 0);
        DWORD wr = WaitForSingleObject(g_guiThread, 2000);
        if (wr == WAIT_TIMEOUT) {
            Wh_Log(L"AudioSwap: GUI thread did not exit within 2 s — leaking handle to avoid race");
        } else {
            CloseHandle(g_guiThread);
        }
        g_guiThread = nullptr;
    }
    if (g_workerThread) {
        DWORD wr = WaitForSingleObject(g_workerThread, 2000);
        if (wr == WAIT_TIMEOUT) {
            Wh_Log(L"AudioSwap: worker thread did not exit within 2 s — leaking handle to avoid race");
        } else {
            CloseHandle(g_workerThread);
        }
        g_workerThread = nullptr;
    }
    if (g_notifEnum && g_deviceNotifier) {
        g_notifEnum->UnregisterEndpointNotificationCallback(g_deviceNotifier);
        g_deviceNotifier->Release(); g_deviceNotifier = nullptr;
        g_notifEnum->Release();      g_notifEnum      = nullptr;
    }
    for (int i = 0; i < MAX_DEVICE_SLOTS; i++) {
        if (g_iconDev[i])    { DestroyIcon(g_iconDev[i]);      g_iconDev[i]     = nullptr; }
        if (g_hIconDevBmp[i]){ DeleteObject(g_hIconDevBmp[i]); g_hIconDevBmp[i] = nullptr; }
    }
    if (g_hWindHawkIcon){ DestroyIcon(g_hWindHawkIcon);  g_hWindHawkIcon = nullptr; }
    if (g_hWindHawkBmp) { DeleteObject(g_hWindHawkBmp);  g_hWindHawkBmp  = nullptr; }

    UnregisterClassW(L"AudioSwapPlusDotsWindowClass", GetModuleHandleW(nullptr));
    DeleteCriticalSection(&g_batteryLock);
    DeleteCriticalSection(&g_stateLock);
    ExitProcess(0);
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod implementation for mods which don't need to inject to other
// processes or hook other functions. Context:
// https://github.com/ramensoftware/windhawk/wiki/Mods-as-tools:-Running-mods-in-a-dedicated-process
//
// The mod will load and run in a dedicated windhawk.exe process.
//
// Paste the code below as part of the mod code, and use these callbacks:
// * WhTool_ModInit
// * WhTool_ModSettingsChanged
// * WhTool_ModUninit
//
// Currently, other callbacks are not supported.

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
