#pragma once
#include <windows.h>
#include <string>

namespace imago {
struct Hotkey {
    UINT modifiers{MOD_CONTROL|MOD_ALT};
    UINT key{};
    bool empty() const { return key == 0; }
    bool operator==(const Hotkey&) const = default;
};
enum class TrayLeftClickAction { Capture = 0, ShowWindow = 1, RecordVideo = 2 };
struct Settings {
    Hotkey capture{MOD_CONTROL|MOD_ALT,'A'},pin{MOD_CONTROL|MOD_ALT,'P'};
    Hotkey recordVideo{MOD_ALT,'R'},recordGif{MOD_ALT,'G'};
    bool windowSnap{true};
    bool startup{};
    bool startMinimized{};
    TrayLeftClickAction trayLeftClick{TrayLeftClickAction::Capture};
    bool systemAccent{true};
    COLORREF accentColor{RGB(0,103,192)};
    bool animations{true};
    bool checkUpdates{true};
};
Settings LoadSettings();
std::wstring HotkeyText(Hotkey hotkey);
class HotkeyBindings {
public:
    void Initialize(HWND owner,const Settings& settings);
    void Clear();
    bool ApplyAndSave(const Settings& settings,std::wstring& error);
    int CaptureId() const { return captureId_; }
    int PinId() const { return pinId_; }
    int RecordVideoId() const { return recordVideoId_; }
    int RecordGifId() const { return recordGifId_; }
private:
    HWND owner_{};
    Settings current_;
    int captureId_{},pinId_{},recordVideoId_{},recordGifId_{};
};
bool ShowSettingsDialog(HINSTANCE instance,HWND owner,Settings& settings,HotkeyBindings& bindings);
bool HandleSettingsHotkey(LPARAM keyData);
}
