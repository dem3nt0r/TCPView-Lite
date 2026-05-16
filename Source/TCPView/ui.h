#pragma once
#include <windows.h>

void InitListView(HWND hwnd);
void AddRow(const char* local, const char* remote, DWORD pid);

extern HWND g_hListView;