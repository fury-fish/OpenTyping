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
#include "AppDelegate.h"
#include "SwitchKey.h"
#include <Shlobj.h>
#include <thread>

static AppDelegate* _instance;

//see document in Engine.h
int vLanguage = 1;
int vInputType = 0;
int vFreeMark = 0;
int vCodeTable = 0;
int vCheckSpelling = 1;
int vUseModernOrthography = 1;
int vQuickTelex = 0;
int vSwitchKeyStatus = SwitchKey::DEFAULT_STATUS;
int vRestoreIfWrongSpelling = 1;
int vFixRecommendBrowser = 0;
int vUseMacro = 1;
int vUseMacroInEnglishMode = 1;
int vAutoCapsMacro = 0;
int vSendKeyStepByStep = 1;
int vUseSmartSwitchKey = 1;
int vUpperCaseFirstChar = 0;
int vTempOffSpelling = 0;
int vAllowConsonantZFWJ = 0;
int vQuickStartConsonant = 0;
int vQuickEndConsonant = 0;
int vOtherLanguage = 1;
int vRememberCode = 1;
int vTempOffOpenTyping = 0;
int vAutoDetectLanguage = 0;

int vUseGrayIcon = 0;
int vShowOnStartUp = 0;
int vRunWithWindows = 1;

int vSupportMetroApp = 1;
int vCreateDesktopShortcut = 0;
int vRunAsAdmin = 0;
int vCheckNewVersion = 0;
//beta feature
int vFixChromiumBrowser = 0; //new on version 2.0

bool AppDelegate::isDialogMsg(MSG & msg) const {
	return (mainDialog != NULL && IsDialogMessage(mainDialog->getHwnd(), &msg)) ||
		(macroDialog != NULL && IsDialogMessage(macroDialog->getHwnd(), &msg)) || 
		(convertDialog != NULL && IsDialogMessage(convertDialog->getHwnd(), &msg));
}

void AppDelegate::checkUpdate(const bool& isSilent) {
	if (checkingUpdate)
		return;
	checkingUpdate = true;
	const HWND trayWindow = SystemTrayHelper::getWindow();
	//this thread runs the keyboard hook: it must not wait for the network
	std::thread([trayWindow, isSilent] {
		string* newVersion = new string();
		const UpdateStatus status = OpenTypingManager::checkUpdate(*newVersion);
		if (!PostMessage(trayWindow, WM_UPDATE_CHECKED, MAKEWPARAM(status, isSilent), (LPARAM)newVersion))
			delete newVersion;
	}).detach();
}

void AppDelegate::onUpdateChecked(const UpdateStatus& status, const string& newVersion, const bool& isSilent) {
	checkingUpdate = false;
	if (mainDialog)
		mainDialog->fillData();
	const HWND owner = mainDialog ? mainDialog->getHwnd() : NULL;

	if (status == UpdateStatus::Available) {
		const wstring message = L"OpenTyping có phiên bản mới (" + utf8ToWideString(newVersion) + L"), bạn có muốn cập nhật không?";
		if (MessageBox(owner, message.c_str(), _T("OpenTyping Update"), MB_ICONEXCLAMATION | MB_YESNO) == IDYES) {
			//Call OpenTypingUpdate, it replaces the files of its current directory
			const wstring path = OpenTypingHelper::getFullPath();
			const wstring directory = path.substr(0, path.find_last_of(L'\\'));
			ShellExecute(0, L"", (directory + L"\\OpenTypingUpdate.exe").c_str(), 0, directory.c_str(), SW_SHOWNORMAL);
			onOpenTypingExit();
		}
	} else if (!isSilent) {
		MessageBox(owner, status == UpdateStatus::UpToDate ? _T("Bạn đang dùng phiên bản mới nhất!") : _T("Không kiểm tra được bản mới!"),
			_T("OpenTyping Update"), MB_OK);
	}
}

void AppDelegate::onRunAsAdminChanged() {
	if (!vRunAsAdmin)
		OpenTypingHelper::registerRunOnStartup(false); //remove the task that starts it as admin
	OpenTypingHelper::registerRunOnStartup(vRunWithWindows);
	if (vRunAsAdmin && !IsUserAnAdmin()) {
		const int answer = MessageBox(
			mainDialog ? mainDialog->getHwnd() : NULL,
			_T("Bạn cần phải khởi động lại OpenTyping để kích hoạt chế độ Admin!\nBạn có muốn khởi động lại OpenTyping không?"),
			_T("OpenTyping"),
			MB_ICONEXCLAMATION | MB_YESNO
		);
		if (answer == IDYES && OpenTypingHelper::restartAsAdmin())
			onOpenTypingExit();
	}
}

AppDelegate::AppDelegate() {
	_instance = this;
}

AppDelegate * AppDelegate::getInstance() {
	return _instance;
}

int AppDelegate::run(HINSTANCE hInstance, const bool& isRestarting) {
	this->hInstance = hInstance;

	for (int i = 0; isRestarting && i < 50 && FindWindow(APP_CLASS, NULL); ++i)
		Sleep(100); //the instance that started this one is still closing

	//check app has already run or not
	HWND previousInstance = FindWindow(APP_CLASS, NULL);
	if (previousInstance) {
		MessageBeep(MB_OK);
		SendMessage(previousInstance, WM_USER + 2019, 0, 0);
		PostQuitMessage(0);
		return 0;
	}

	//init OpenTyping Engine
	OpenTypingManager::initEngine();

	SettingsTheme::allowDarkMenus();

	//create system tray
	SystemTrayHelper::createSystemTrayIcon(hInstance);
	SystemTrayHelper::updateData();

	//create main control
	if (vShowOnStartUp)
		createMainDialog();
	MessageBeep(MB_OK);

	//check update
	if (vCheckNewVersion)
		checkUpdate(true);

	MSG msg;
	// Main message loop:
	while (GetMessage(&msg, nullptr, 0, 0))	{
		if (msg.message == WM_KEYDOWN) {
			OpenTypingManager::_lastKeyCode = (UINT16)msg.wParam;
		}
		if (!isDialogMsg(msg)) {
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}
	return 0;
}

void AppDelegate::createMainDialog() {
	if (mainDialog == NULL) {
		mainDialog = new MainControlDialog(hInstance, IDD_DIALOG_MAIN);
		mainDialog->show();
	} else {
		mainDialog->bringOnTop();
	}
}

void AppDelegate::closeDialog(BaseDialog * dialog) {
	dialog->closeDialog();
	if (mainDialog == dialog) {
		delete mainDialog;
		mainDialog = NULL;
	} else if (macroDialog == dialog) {
		delete macroDialog;
		macroDialog = NULL;
	} else if (convertDialog == dialog) {
		delete convertDialog;
		convertDialog = NULL;
	}
}

void AppDelegate::onInputMethodChangedFromHotKey() {
	APP_SET_DATA(vLanguage, vLanguage);
	if (mainDialog) {
		mainDialog->fillData();
	}
	SystemTrayHelper::updateData();
}

void AppDelegate::onDefaultConfig() {
	APP_SET_DATA(vLanguage, 1);
	APP_SET_DATA(vInputType, 0);
	vFreeMark = 0;
	APP_SET_DATA(vCodeTable, 0);
	APP_SET_DATA(vCheckSpelling, 1);
	APP_SET_DATA(vUseModernOrthography, 0);
	APP_SET_DATA(vQuickTelex, 0);
	APP_SET_DATA(vSwitchKeyStatus, SwitchKey::DEFAULT_STATUS);
	APP_SET_DATA(vRestoreIfWrongSpelling, 1);
	APP_SET_DATA(vFixRecommendBrowser, 1);
	APP_SET_DATA(vUseMacro, 1);
	APP_SET_DATA(vUseMacroInEnglishMode, 0);
	APP_SET_DATA(vAutoCapsMacro, 0);
	APP_SET_DATA(vSendKeyStepByStep, 1);
	APP_SET_DATA(vUseSmartSwitchKey, 1);
	APP_SET_DATA(vUpperCaseFirstChar, 0);
	APP_SET_DATA(vAllowConsonantZFWJ, 0);
	APP_SET_DATA(vTempOffSpelling, 0);
	APP_SET_DATA(vQuickStartConsonant, 0);
	APP_SET_DATA(vQuickEndConsonant, 0);

	APP_SET_DATA(vUseGrayIcon, 0);
	APP_SET_DATA(vShowOnStartUp, 1);
	APP_SET_DATA(vRunWithWindows, 1);

	APP_SET_DATA(vSupportMetroApp, 0);
	APP_SET_DATA(vRememberCode, 1);
	APP_SET_DATA(vOtherLanguage, 1);
	APP_SET_DATA(vTempOffOpenTyping, 0);
	APP_SET_DATA(vAutoDetectLanguage, 0);
	APP_SET_DATA(vFixChromiumBrowser, 0);
	vSetCheckSpelling();
	onTableCodeChange();
	OpenTypingHelper::registerRunOnStartup(vRunWithWindows);

	if (mainDialog) {
		mainDialog->fillData();
	}
	SystemTrayHelper::updateData();
}

void AppDelegate::onToggleVietnamese() {
	APP_SET_DATA(vLanguage, vLanguage ? 0 : 1);
	if (mainDialog) {
		mainDialog->fillData();
	}
	
	if (vUseSmartSwitchKey) {
		string& exe = OpenTypingHelper::getLastAppExecuteName();
		setAppInputMethodStatus(exe, vLanguage | (vCodeTable << 1));
		saveSmartSwitchKeyData();
	}
}

void AppDelegate::onToggleCheckSpelling() {
	APP_SET_DATA(vCheckSpelling, vCheckSpelling ? 0 : 1);
	if (mainDialog) {
		mainDialog->fillData();
	}
	vSetCheckSpelling();
}

void AppDelegate::onToggleUseSmartSwitchKey() {
	APP_SET_DATA(vUseSmartSwitchKey, vUseSmartSwitchKey ? 0 : 1);
	if (mainDialog) {
		mainDialog->fillData();
	}
}

void AppDelegate::onToggleUseMacro() {
	APP_SET_DATA(vUseMacro, vUseMacro ? 0 : 1);
	if (mainDialog) {
		mainDialog->fillData();
	}
}

void AppDelegate::onMacroTable() {
	if (macroDialog == NULL) {
		macroDialog = new MacroDialog(hInstance, IDD_DIALOG_MACRO);
		macroDialog->show();
	} else {
		macroDialog->bringOnTop();
	}
}

void AppDelegate::onConvertTool() {
	if (convertDialog == NULL) {
		convertDialog = new ConvertToolDialog(hInstance, IDD_DIALOG_CONVERT_TOOL);
		convertDialog->show();
	} else {
		convertDialog->bringOnTop();
	}
}

void AppDelegate::onQuickConvert() {
	if (OpenTypingHelper::quickConvert()) {
		//alert when complete
		if (!convertToolDontAlertWhenCompleted) {
			TCHAR msg[256];
			LoadString(hInstance, IDS_STRING_CONVERT_COMPLETED, msg, 256);
			MessageBox(NULL, msg, _T("OpenTyping"), MB_OK);
		}
	}
}

void AppDelegate::onInputType(const int & type) {
	APP_SET_DATA(vInputType, type);
	if (mainDialog) {
		mainDialog->fillData();
	}
}

void AppDelegate::onTableCode(const int & code) {
	APP_SET_DATA(vCodeTable, code);
	onTableCodeChange(); //macros are kept in the current code table
	if (mainDialog) {
		mainDialog->fillData();
	}
	if (vRememberCode) {
		setAppInputMethodStatus(OpenTypingHelper::getFrontMostAppExecuteName(), vLanguage | (vCodeTable << 1));
		saveSmartSwitchKeyData();
	}
}

void AppDelegate::onControlPanel() {
	createMainDialog();
}

void AppDelegate::onOpenTypingAbout() {
	createMainDialog();
	mainDialog->showAbout();
}

void AppDelegate::onOpenTypingExit() {
	OpenTypingManager::freeEngine();
	SystemTrayHelper::removeSystemTray();
	PostQuitMessage(0);
}
