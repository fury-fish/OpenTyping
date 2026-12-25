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
#include "MainControlDialog.h"
#include "ConvertToolDialog.h"
#include "MacroDialog.h"
#include "SettingsTheme.h"

class BaseDialog;
class AppDelegate {
private:
	HINSTANCE hInstance;
	MainControlDialog* mainDialog = NULL;
	BaseDialog *macroDialog = NULL, *convertDialog = NULL;
	bool checkingUpdate = false;
private:
	bool isDialogMsg(MSG &msg) const;
public:
	AppDelegate();
	static AppDelegate* getInstance();
	int run(HINSTANCE hInstance, const bool& isRestarting);
	void checkUpdate(const bool& isSilent);
	bool isCheckingUpdate() const { return checkingUpdate; }
	void createMainDialog();
	void closeDialog(BaseDialog* dialog);
public: //event
	void onInputMethodChangedFromHotKey();
	void onDefaultConfig();
	void onUpdateChecked(const UpdateStatus& status, const string& newVersion, const bool& isSilent);
	void onRunAsAdminChanged();

	void onToggleVietnamese();
	void onToggleCheckSpelling();
	void onToggleUseSmartSwitchKey();
	void onToggleUseMacro();

	void onMacroTable();
	void onConvertTool();
	void onQuickConvert();

	void onInputType(const int& type);
	void onTableCode(const int& code);

	void onControlPanel();
	void onOpenTypingAbout();
	void onOpenTypingExit();
};