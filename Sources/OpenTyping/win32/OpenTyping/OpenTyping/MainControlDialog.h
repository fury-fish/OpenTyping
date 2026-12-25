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
#include "BaseDialog.h"
#include "SettingsTheme.h"

enum SettingsPane { PANE_TYPING, PANE_SPELLING, PANE_SHORTCUTS, PANE_SYSTEM, PANE_ADVANCED, PANE_ABOUT, PANE_COUNT };

struct SettingsOption;
class AppDelegate;

class MainControlDialog : public BaseDialog {
private:
	enum class Look { Switch, Segment, Popup, PushButton, Link, Label, SecondaryLabel, Heading, Title };

	struct Control {
		HWND hWnd;
		SettingsPane pane;
		Look look;
		bool isOnCard;
		const SettingsOption* option; //only for a Switch
	};

	struct Card {
		SettingsPane pane;
		RECT rect;
		vector<int> separators;
	};

	int dpi = 96;
	SettingsTheme theme;
	HFONT textFont = NULL, smallFont = NULL, headingFont = NULL, titleFont = NULL, iconFont = NULL;
	HBRUSH windowBrush = NULL, cardBrush = NULL;
	HWND sidebar = NULL;
	HICON appIcon = NULL;
	vector<Control> controls;
	vector<Card> cards;
	SettingsPane pane = PANE_TYPING;
	int cursorY = 0; //where the next row of the pane being built goes
private:
	void initDialog();
	void loadTheme();
	void buildPanes();
	int scale(const int& size) const { return MulDiv(size, dpi, 96); }

	void beginPane(const SettingsPane& pane);
	void beginCard(LPCTSTR heading = NULL);
	RECT addRow(const int& height);
	void endCard();
	HWND addControl(const Look& look, const int& id, LPCTSTR text, const RECT& rect, const DWORD& style = 0, const SettingsOption* option = NULL);
	void addSwitches(const vector<const SettingsOption*>& options);
	void addSwitch(const SettingsOption* option);
	HWND addLabeled(const Look& look, const int& id, LPCTSTR label, LPCTSTR help, LPCTSTR text, const int& width);
	void buildAboutPane();

	void showPane(const SettingsPane& pane);
	Control* find(const HWND& hWnd);
	void setText(const int& id, const wstring& text);

	void paint();
	void drawControl(NMCUSTOMDRAW* draw, const Control& control);
	void drawSwitch(const HDC& hdc, RECT rect, const Control& control, const bool& isOn, const bool& isHot, const bool& isEnabled);
	void drawSidebarItem(const DRAWITEMSTRUCT& item);

	void onCommand(const int& id, const int& code, const HWND& hWnd);
	void onSwitch(const SettingsOption& option);
	void onPopup(const HWND& hButton, const vector<LPCTSTR>& items, const int& selected, void (AppDelegate::*onSelected)(const int&));
	void onReset();

	void startRecording();
	void stopRecording();
	static bool onRecordedKey(DWORD vkCode, bool isDown);
protected:
	INT_PTR eventProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) override;
public:
	MainControlDialog(const HINSTANCE& hInstance, const int& resourceId);
	virtual ~MainControlDialog();
	virtual void fillData() override;
	void showAbout();
};
