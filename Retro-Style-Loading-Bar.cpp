// Developer: Walton Surratt
// Date: 2026-04-21
// Copyright © 2026 Walton Surratt. All rights reserved.
// Description: This demonstrates a retro-style loading bar built using only the Win32 API and GDI for rendering. It is fast, efficient, and easy to add in to a custom downloader.

// Retro-Style-Loading-Bar.cpp : Defines the entry point for the application.
#include <windows.h>

#define TIMER_ID 1
#define TOTAL_TIME_MS 10000
#define TICK_MS 100
#define TOTAL_KB 240000

int progressPercent = 0;
int progressKB = 0;

const COLORREF GREEN = RGB(0, 255, 0);
const COLORREF DARK_GREEN = RGB(0, 180, 0);
const COLORREF BLACK = RGB(0, 0, 0);

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
        SetTimer(hwnd, TIMER_ID, TICK_MS, NULL);
        break;

    case WM_TIMER:
        if (progressPercent < 100)
        {
            progressPercent++;
            progressKB = (progressPercent * TOTAL_KB) / 100;
            InvalidateRect(hwnd, NULL, TRUE);
        }
        else
        {
            KillTimer(hwnd, TIMER_ID);
        }
        break;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        RECT rc;
        GetClientRect(hwnd, &rc);

        // Background
        HBRUSH bgBrush = CreateSolidBrush(BLACK);
        FillRect(hdc, &rc, bgBrush);
        DeleteObject(bgBrush);

        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, GREEN);

        HFONT font = CreateFontW(
            20, 0, 0, 0, FW_BOLD,
            FALSE, FALSE, FALSE,
            DEFAULT_CHARSET,
            OUT_OUTLINE_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            FF_MODERN,
            L"Consolas"
        );
        SelectObject(hdc, font);

        // Text above bar (percentage)
        wchar_t percentText[64];
        wsprintfW(percentText, L"%d%%", progressPercent);
        TextOutW(hdc, 40, 20, percentText, lstrlenW(percentText));

        // Progress bar dimensions
        int barX = 40;
        int barY = 55;
        int barWidth = 420;
        int barHeight = 24;

        // Bar frame
        HPEN framePen = CreatePen(PS_SOLID, 2, GREEN);
        SelectObject(hdc, framePen);
        SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, barX, barY, barX + barWidth, barY + barHeight);

        // Filled portion
        int fillWidth = (barWidth * progressPercent) / 100;
        if (fillWidth > 0)
        {
            HBRUSH fillBrush = CreateSolidBrush(DARK_GREEN);
            RECT fillRect = {
                barX + 2,
                barY + 2,
                barX + fillWidth - 2,
                barY + barHeight - 2
            };
            FillRect(hdc, &fillRect, fillBrush);
            DeleteObject(fillBrush);
        }

        // Text below bar (KB)
        wchar_t sizeText[128];
        wsprintfW(sizeText, L"%d KB / %d KB", progressKB, TOTAL_KB);
        TextOutW(hdc, 40, 90, sizeText, lstrlenW(sizeText));

        DeleteObject(framePen);
        DeleteObject(font);

        EndPaint(hwnd, &ps);
        break;
    }

    case WM_DESTROY:
        KillTimer(hwnd, TIMER_ID);
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }
    return 0;
}

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int nCmdShow)
{
    const wchar_t CLASS_NAME[] = L"RetroDownloaderDemo";

    WNDCLASSW wc{};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszClassName = CLASS_NAME;

    // Add custom icon
    wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(101));


    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Retro Downloader Bar Demo",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU,
        CW_USEDEFAULT, CW_USEDEFAULT,
        520, 160,
        NULL, NULL,
        hInstance,
        NULL
    );

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageW(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }
    return 0;
}
