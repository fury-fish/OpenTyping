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
#pragma once
#include "stdafx.h"

//colors of the settings window: light, dark or high contrast, as set in Windows
struct SettingsTheme {
	COLORREF window, sidebar, card, border, text, secondaryText, disabledText;
	COLORREF accent, onAccent, control, controlHot, switchBorder;
	bool isDark;

	static SettingsTheme load();
	static void allowDarkMenus();
	void applyToTitleBar(const HWND& hWnd) const;
};

void fillRoundRect(const HDC& hdc, const RECT& rect, const int& radius, const COLORREF& fill, const COLORREF& border);

//draws off screen, then copies everything at once
class PaintBuffer {
private:
	HDC target, memory;
	HBITMAP bitmap;
	HGDIOBJ oldBitmap;
	RECT rect;
public:
	PaintBuffer(const HDC& target, const RECT& rect);
	~PaintBuffer();
	HDC dc() const { return memory; }
};
