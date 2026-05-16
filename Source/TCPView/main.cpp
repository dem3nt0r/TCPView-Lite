#include <windows.h>

#include "ui.h"
#include "monitor.h"

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
        InitListView(hwnd);
        CreateThread(NULL, 0, MonitorThread, NULL, 0, NULL);
        break;

    case WM_SIZE:
        MoveWindow(g_hListView, 0, 0,
            LOWORD(lParam), HIWORD(lParam), TRUE);
        break;

    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int nCmdShow)
{
    WNDCLASSW wc = { 0 };

    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.lpszClassName = L"TCPVIEW_GUI";

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        L"TCPVIEW_GUI",
        L"Mini TCPView",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        900, 600,
        NULL, NULL,
        hInst,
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