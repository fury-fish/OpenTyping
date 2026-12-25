/*----------------------------------------------------------
OpenTyping - The Cross platform Open source Vietnamese Keyboard application.

Copyright (C) 2019 Mai Vu Tuyen
Contact: maivutuyen.91@gmail.com
Github: https://github.com/fury-fish/OpenTyping
Fanpage: https://www.facebook.com/OpenKeyVN

This file is belong to the OpenTyping project, Win32 version
which is released under GPL license.
You can fork, modify, improve this program. If you
redistribute your new version, it MUST be open source.
-----------------------------------------------------------*/
#include "SettingsTheme.h"
#include <objidl.h>
#include <dwmapi.h>
#include <gdiplus.h>

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "dwmapi.lib")

#define FIRST_DARK_BUILD 17763
#define UXTHEME_ALLOW_DARK_MODE_ORDINAL 135
#define DWM_DARK_TITLE_BAR 20
#define DWM_DARK_TITLE_BAR_BEFORE_20H1 19

static bool isHighContrast() {
	HIGHCONTRAST contrast = { sizeof(contrast) };
	return SystemParametersInfo(SPI_GETHIGHCONTRAST, sizeof(contrast), &contrast, 0) && (contrast.dwFlags & HCF_HIGHCONTRASTON);
}

static bool isDarkMode() {
	DWORD isLight = 1, size = sizeof(isLight);
	RegGetValue(HKEY_CURRENT_USER, _T("Software\\Microsoft\\Windows\\CurrentVersion\\Themes\\Personalize"), _T("AppsUseLightTheme"),
		RRF_RT_REG_DWORD, NULL, &isLight, &size);
	return !isLight;
}

SettingsTheme SettingsTheme::load() {
	if (isHighContrast()) {
		const COLORREF window = GetSysColor(COLOR_WINDOW), text = GetSysColor(COLOR_WINDOWTEXT);
		return { window, window, window, text, text, text, GetSysColor(COLOR_GRAYTEXT),
			GetSysColor(COLOR_HIGHLIGHT), GetSysColor(COLOR_HIGHLIGHTTEXT), window, window, text, false };
	}
	if (isDarkMode()) {
		return { RGB(32, 32, 32), RGB(40, 40, 40), RGB(45, 45, 45), RGB(60, 60, 60), RGB(255, 255, 255), RGB(176, 176, 176), RGB(120, 120, 120),
			RGB(76, 194, 255), RGB(0, 0, 0), RGB(61, 61, 61), RGB(72, 72, 72), RGB(158, 158, 158), true };
	}
	return { RGB(246, 246, 246), RGB(236, 236, 236), RGB(255, 255, 255), RGB(226, 226, 226), RGB(27, 27, 27), RGB(97, 97, 97), RGB(160, 160, 160),
		RGB(0, 103, 192), RGB(255, 255, 255), RGB(251, 251, 251), RGB(240, 240, 240), RGB(135, 135, 135), false };
}

//Windows has no documented way to get dark menus in a desktop app. Where this is missing, menus stay light.
void SettingsTheme::allowDarkMenus() {
	TCHAR build[16] = { 0 };
	DWORD size = sizeof(build);
	RegGetValue(HKEY_LOCAL_MACHINE, _T("SOFTWARE\\Microsoft\\Windows NT\\CurrentVersion"), _T("CurrentBuildNumber"), RRF_RT_REG_SZ, NULL, build, &size);
	if (_ttoi(build) < FIRST_DARK_BUILD)
		return;
	const HMODULE uxtheme = LoadLibraryEx(_T("uxtheme.dll"), NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
	if (!uxtheme)
		return;
	typedef int (WINAPI *SetPreferredAppMode)(int mode);
	const auto setMode = (SetPreferredAppMode)GetProcAddress(uxtheme, MAKEINTRESOURCEA(UXTHEME_ALLOW_DARK_MODE_ORDINAL));
	if (setMode)
		setMode(1); //follow the setting of Windows
}

void SettingsTheme::applyToTitleBar(const HWND& hWnd) const {
	const BOOL value = isDark;
	if (FAILED(DwmSetWindowAttribute(hWnd, DWM_DARK_TITLE_BAR, &value, sizeof(value))))
		DwmSetWindowAttribute(hWnd, DWM_DARK_TITLE_BAR_BEFORE_20H1, &value, sizeof(value));
}

void fillRoundRect(const HDC& hdc, const RECT& rect, const int& radius, const COLORREF& fill, const COLORREF& border) {
	static ULONG_PTR token = 0;
	if (!token) {
		Gdiplus::GdiplusStartupInput input;
		Gdiplus::GdiplusStartup(&token, &input, NULL);
	}
	const int d = radius * 2;
	const int right = rect.right - 1 - d, bottom = rect.bottom - 1 - d;
	Gdiplus::GraphicsPath path;
	path.AddArc((INT)rect.left, (INT)rect.top, d, d, 180, 90);
	path.AddArc(right, (int)rect.top, d, d, 270, 90);
	path.AddArc(right, bottom, d, d, 0, 90);
	path.AddArc((int)rect.left, bottom, d, d, 90, 90);
	path.CloseFigure();

	Gdiplus::Graphics graphics(hdc);
	graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);
	const Gdiplus::SolidBrush brush(Gdiplus::Color(GetRValue(fill), GetGValue(fill), GetBValue(fill)));
	const Gdiplus::Pen pen(Gdiplus::Color(GetRValue(border), GetGValue(border), GetBValue(border)));
	graphics.FillPath(&brush, &path);
	graphics.DrawPath(&pen, &path);
}

PaintBuffer::PaintBuffer(const HDC& target, const RECT& rect) : target(target), rect(rect) {
	memory = CreateCompatibleDC(target);
	bitmap = CreateCompatibleBitmap(target, rect.right - rect.left, rect.bottom - rect.top);
	oldBitmap = SelectObject(memory, bitmap);
	SetWindowOrgEx(memory, rect.left, rect.top, NULL);
}

PaintBuffer::~PaintBuffer() {
	BitBlt(target, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top, memory, rect.left, rect.top, SRCCOPY);
	SelectObject(memory, oldBitmap);
	DeleteObject(bitmap);
	DeleteDC(memory);
}
