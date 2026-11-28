
#include <windows.h>
#include <string>
#include <memory>
#include <cstring>
#include "../dependencies/KeyAuth-SDK/auth.hpp"

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

// KeyAuth configuration
static const std::string APP_NAME = "Fitt's Application";
static const std::string OWNER_ID = "rUEgQ4Ym1T";
static const std::string APP_VERSION = "1.0";
static const std::string API_URL = "https://keyauth.win/api/1.3/";

static KeyAuth::api KeyAuthApp(
    APP_NAME,
    OWNER_ID,
    APP_VERSION,
    API_URL,
    ""
);

HWND hKey, hStatus, hLogin;
HFONT hTitle, hSubtitle, hNormal, hButton;
HBRUSH hBackground, hPanel, hEditBrush;

COLORREF RED = RGB(235, 35, 55);
COLORREF WHITE = RGB(245, 245, 245);
COLORREF GRAY = RGB(155, 155, 155);

COLORREF statusColor = RGB(180, 180, 180);

void SetStatus(const char* message, COLORREF color)
{
    statusColor = color;
    SetWindowTextA(hStatus, message);
    InvalidateRect(hStatus, NULL, TRUE);
}

void ValidateLicense(HWND hwnd)
{
    char key[512] = {};

    GetWindowTextA(hKey, key, sizeof(key));

    if (strlen(key) == 0)
    {
        SetStatus("Please enter your license key.",
            RGB(255, 75, 75));
        return;
    }

    EnableWindow(hLogin, FALSE);
    SetStatus("Connecting to KeyAuth...",
        RGB(220, 220, 220));

    try
    {
        KeyAuthApp.init();

        if (!KeyAuthApp.response.success)
        {
            SetStatus("Initialization failed.",
                RGB(255, 70, 70));
            SecureZeroMemory(key, sizeof(key));
            EnableWindow(hLogin, TRUE);
            return;
        }

        KeyAuthApp.license(key);

        if (KeyAuthApp.response.success)
        {
            SetStatus("LICENSE VERIFIED SUCCESSFULLY!",
                RGB(70, 220, 120));
        }
        else
        {
            SetStatus("Invalid license key.",
                RGB(255, 70, 70));
        }
    }
    catch (...)
    {
        SetStatus("Authentication error.",
            RGB(255, 70, 70));
    }

    SecureZeroMemory(key, sizeof(key));
    EnableWindow(hLogin, TRUE);
}

void DrawPanel(HDC hdc, RECT rect)
{
    HBRUSH brush = CreateSolidBrush(RGB(19, 19, 22));
    HPEN pen = CreatePen(PS_SOLID, 1, RGB(55, 55, 60));

    HGDIOBJ oldBrush = SelectObject(hdc, brush);
    HGDIOBJ oldPen = SelectObject(hdc, pen);

    RoundRect(hdc, rect.left, rect.top,
        rect.right, rect.bottom, 12, 12);

    SelectObject(hdc, oldBrush);
    SelectObject(hdc, oldPen);

    DeleteObject(brush);
    DeleteObject(pen);
}

LRESULT CALLBACK WindowProc(
    HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
    {
        hBackground = CreateSolidBrush(RGB(9, 9, 11));
        hPanel = CreateSolidBrush(RGB(19, 19, 22));
        hEditBrush = CreateSolidBrush(RGB(29, 29, 33));

        hTitle = CreateFontA(
            38, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH, "Arial");

        hSubtitle = CreateFontA(
            12, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH, "Arial");

        hNormal = CreateFontA(
            14, 0, 0, 0, FW_NORMAL,
            FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH, "Arial");

        hButton = CreateFontA(
            15, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE, DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH, "Arial");

        HWND title = CreateWindowExA(
            0, "STATIC", "FITT PRIVATE",
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            65, 55, 390, 48,
            hwnd, NULL, NULL, NULL);

        SendMessageA(title, WM_SETFONT, (WPARAM)hTitle, TRUE);

        HWND subtitle = CreateWindowExA(
            0, "STATIC", "PREMIUM GAMING AUTHENTICATION",
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            65, 108, 390, 22,
            hwnd, NULL, NULL, NULL);

        SendMessageA(subtitle, WM_SETFONT, (WPARAM)hSubtitle, TRUE);

        HWND line = CreateWindowExA(
            0, "STATIC", "",
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            155, 145, 210, 3,
            hwnd, NULL, NULL, NULL);

        hKey = CreateWindowExA(
            WS_EX_CLIENTEDGE,
            "EDIT", "",
            WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
            90, 205, 340, 42,
            hwnd, NULL, NULL, NULL);

        SendMessageA(hKey, WM_SETFONT, (WPARAM)hNormal, TRUE);

        HWND label = CreateWindowExA(
            0, "STATIC", "LICENSE KEY",
            WS_CHILD | WS_VISIBLE,
            90, 178, 340, 22,
            hwnd, NULL, NULL, NULL);

        SendMessageA(label, WM_SETFONT, (WPARAM)hSubtitle, TRUE);

        hLogin = CreateWindowExA(
            0, "BUTTON", "LOGIN",
            WS_CHILD | WS_VISIBLE | BS_OWNERDRAW,
            90, 275, 340, 46,
            hwnd, (HMENU)1001, NULL, NULL);

        SendMessageA(hLogin, WM_SETFONT, (WPARAM)hButton, TRUE);

        hStatus = CreateWindowExA(
            0, "STATIC", "Enter your license key.",
            WS_CHILD | WS_VISIBLE | SS_CENTER,
            65, 340, 390, 25,
            hwnd, NULL, NULL, NULL);

        SendMessageA(hStatus, WM_SETFONT, (WPARAM)hNormal, TRUE);

        return 0;
    }

    case WM_DRAWITEM:
    {
        LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;

        if (dis->CtlID == 1001)
        {
            HBRUSH brush = CreateSolidBrush(
                IsWindowEnabled(hLogin)
                ? RGB(190, 20, 40)
                : RGB(85, 25, 32));

            FillRect(dis->hDC, &dis->rcItem, brush);
            DeleteObject(brush);

            SetBkMode(dis->hDC, TRANSPARENT);
            SetTextColor(dis->hDC, WHITE);

            DrawTextA(dis->hDC, "LOGIN", -1,
                &dis->rcItem,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE);

            return TRUE;
        }
        break;
    }

    case WM_COMMAND:
        if (LOWORD(wParam) == 1001)
        {
            ValidateLicense(hwnd);
            return 0;
        }
        break;

    case WM_CTLCOLORSTATIC:
    {
        HDC hdc = (HDC)wParam;
        HWND control = (HWND)lParam;

        SetBkMode(hdc, OPAQUE);
        SetBkColor(hdc, RGB(9, 9, 11));

        if (control == hStatus)
            SetTextColor(hdc, statusColor);
        else if (control == GetDlgItem(hwnd, 0))
            SetTextColor(hdc, RED);
        else
            SetTextColor(hdc, GRAY);

        return (LRESULT)hBackground;
    }

    case WM_CTLCOLOREDIT:
    {
        HDC hdc = (HDC)wParam;
        SetBkColor(hdc, RGB(29, 29, 33));
        SetTextColor(hdc, WHITE);
        return (LRESULT)hEditBrush;
    }

    case WM_ERASEBKGND:
    {
        RECT rect;
        GetClientRect(hwnd, &rect);
        FillRect((HDC)wParam, &rect, hBackground);

        RECT panel = { 45, 30, 475, 380 };
        DrawPanel((HDC)wParam, panel);

        HBRUSH redBrush = CreateSolidBrush(RED);
        RECT line = { 155, 145, 365, 148 };
        FillRect((HDC)wParam, &line, redBrush);
        DeleteObject(redBrush);

        return 1;
    }

    case WM_DESTROY:
        DeleteObject(hBackground);
        DeleteObject(hPanel);
        DeleteObject(hEditBrush);
        DeleteObject(hTitle);
        DeleteObject(hSubtitle);
        DeleteObject(hNormal);
        DeleteObject(hButton);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(
    HINSTANCE hInstance, HINSTANCE,
    LPSTR, int nCmdShow)
{
    const char CLASS_NAME[] = "FITT_AUTH_WINDOW";

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0, CLASS_NAME,
        "FITT PRIVATE | Authentication",
        WS_OVERLAPPED | WS_CAPTION |
        WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT,
        520, 470,
        NULL, NULL, hInstance, NULL);

    if (!hwnd)
        return 1;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {};

    while (GetMessageA(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return (int)msg.wParam;
}
