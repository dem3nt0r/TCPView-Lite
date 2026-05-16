#define WIN32_LEAN_AND_MEAN

#include <windows.h>
#include <commctrl.h>

#include "ui.h"

#include <stdio.h>

#pragma comment(lib, "comctl32.lib")

HWND g_hListView;

void InitListView(HWND hwnd)
{
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(icex);
    icex.dwICC = ICC_LISTVIEW_CLASSES;
    InitCommonControlsEx(&icex);

    g_hListView = CreateWindowExW(
        0,
        WC_LISTVIEWW,
        L"",
        WS_CHILD | WS_VISIBLE | LVS_REPORT,
        0, 0, 800, 600,
        hwnd,
        NULL,
        GetModuleHandleW(NULL),
        NULL
    );

    ListView_SetExtendedListViewStyle(
        g_hListView,
        LVS_EX_FULLROWSELECT | LVS_EX_GRIDLINES
    );

    LVCOLUMNW col = { 0 };
    col.mask = LVCF_TEXT | LVCF_WIDTH;

    col.pszText = (LPWSTR)L"Local";
    col.cx = 200;
    ListView_InsertColumn(g_hListView, 0, &col);

    col.pszText = (LPWSTR)L"Remote";
    col.cx = 200;
    ListView_InsertColumn(g_hListView, 1, &col);

    col.pszText = (LPWSTR)L"PID";
    col.cx = 100;
    ListView_InsertColumn(g_hListView, 2, &col);
}

void AddRow(const char* local, const char* remote, DWORD pid)
{
    wchar_t wlocal[128];
    wchar_t wremote[128];
    wchar_t wpid[32];

    MultiByteToWideChar(CP_ACP, 0, local, -1, wlocal, 128);
    MultiByteToWideChar(CP_ACP, 0, remote, -1, wremote, 128);

    LVITEMW item = { 0 };
    item.mask = LVIF_TEXT;
    item.iItem = ListView_GetItemCount(g_hListView);
    item.pszText = wlocal;

    int index = ListView_InsertItem(g_hListView, &item);

    ListView_SetItemText(g_hListView, index, 1, wremote);

    swprintf_s(wpid, 32, L"%lu", pid);
    ListView_SetItemText(g_hListView, index, 2, wpid);
}