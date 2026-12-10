#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <cwchar>
#include <string>

namespace {
HWND display;
std::wstring input = L"0";
double storedValue = 0;
wchar_t operation = 0;
bool replaceInput = false;

double currentValue() {
    return std::wcstod(input.c_str(), nullptr);
}

void setDisplay(double value) {
    wchar_t text[64]{};
    std::swprintf(text, 64, L"%.10g", value);
    input = text;
    SetWindowTextW(display, input.c_str());
}

void calculate() {
    const double value = currentValue();
    if (operation == L'+') storedValue += value;
    else if (operation == L'-') storedValue -= value;
    else if (operation == L'*') storedValue *= value;
    else if (operation == L'/') {
        if (value == 0) {
            input = L"Error";
            SetWindowTextW(display, input.c_str());
            operation = 0;
            replaceInput = true;
            return;
        }
        storedValue /= value;
    }
    setDisplay(storedValue);
}

LRESULT CALLBACK windowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam) {
    if (message == WM_CREATE) {
        display = CreateWindowW(L"STATIC", L"0",
            WS_CHILD | WS_VISIBLE | SS_RIGHT,
            12, 12, 236, 42, window, nullptr, nullptr, nullptr);
        const wchar_t* labels[] = {
            L"7", L"8", L"9", L"/", L"4", L"5", L"6", L"*",
            L"1", L"2", L"3", L"-", L"C", L"0", L".", L"+", L"="
        };
        for (int i = 0; i < 17; ++i) {
            const int x = i == 16 ? 72 : 12 + i % 4 * 60;
            const int y = 64 + i / 4 * 54;
            CreateWindowW(L"BUTTON", labels[i], WS_CHILD | WS_VISIBLE,
                x, y, i == 16 ? 114 : 54, 46, window,
                reinterpret_cast<HMENU>(labels[i][0]), nullptr, nullptr);
        }
        return 0;
    }
    if (message == WM_COMMAND) {
        const wchar_t key = static_cast<wchar_t>(LOWORD(wParam));
        if (key >= L'0' && key <= L'9') {
            if (replaceInput || input == L"0" || input == L"Error") input.clear();
            input += key;
            SetWindowTextW(display, input.c_str());
            replaceInput = false;
        } else if (key == L'.') {
            if (replaceInput || input == L"Error") input = L"0";
            if (input.find(L'.') == std::wstring::npos) input += L'.';
            SetWindowTextW(display, input.c_str());
            replaceInput = false;
        } else if (key == L'C') {
            input = L"0";
            storedValue = 0;
            operation = 0;
            replaceInput = false;
            SetWindowTextW(display, input.c_str());
        } else if (key == L'=') {
            if (operation) calculate();
            operation = 0;
            replaceInput = true;
        } else {
            if (input == L"Error") return 0;
            if (operation && !replaceInput) calculate();
            storedValue = currentValue();
            operation = key;
            replaceInput = true;
        }
        return 0;
    }
    if (message == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(window, message, wParam, lParam);
}
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int showCommand) {
    WNDCLASSW cls{};
    cls.lpfnWndProc = windowProcedure;
    cls.hInstance = instance;
    cls.lpszClassName = L"Calculator";
    cls.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    RegisterClassW(&cls);

    RECT bounds{0, 0, 260, 350};
    AdjustWindowRect(&bounds, WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU, FALSE);
    const int width = bounds.right - bounds.left;
    const int height = bounds.bottom - bounds.top;
    HWND window = CreateWindowW(cls.lpszClassName, L"Calculator",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        (GetSystemMetrics(SM_CXSCREEN) - width) / 2,
        (GetSystemMetrics(SM_CYSCREEN) - height) / 2,
        width, height, nullptr, nullptr, instance, nullptr);
    if (!window) return 1;
    ShowWindow(window, showCommand);

    MSG message{};
    while (GetMessageW(&message, nullptr, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return static_cast<int>(message.wParam);
}
