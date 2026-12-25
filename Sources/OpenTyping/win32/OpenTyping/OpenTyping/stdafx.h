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

// stdafx.h : include file for standard system include files,
// or project specific include files that are used frequently, but
// are changed infrequently
//

#pragma once

#include "targetver.h"

#define WIN32_LEAN_AND_MEAN             // Exclude rarely-used stuff from Windows headers

// Windows Header Files
#include <windows.h>

// C RunTime Header Files
#include <stdlib.h>
#include <malloc.h>
#include <memory.h>
#include <tchar.h>
#include <string>
#include <vector>

#include <shellapi.h>
#include <Commctrl.h>
#include <psapi.h>

#include "resource.h"

#include "../../../engine/Engine.h"

#include "OpenTypingManager.h"
#include "OpenTypingHelper.h"
#include "SystemTrayHelper.h"

using namespace std;

extern wchar_t _logBuffer[1024];
#define LOG(...)  wsprintfW(_logBuffer, __VA_ARGS__); \
					OutputDebugString(_logBuffer);

#define APP_SET_DATA(KEY, VAL) do { KEY = VAL; OpenTypingHelper::setRegInt(_T(#KEY), KEY); } while (0)
#define APP_GET_DATA(KEY, DEFAULT_VAL) KEY = OpenTypingHelper::getRegInt(_T(#KEY), DEFAULT_VAL)

#define APP_CLASS _T("OpenTypingVietnameseInputMethod")
#define RESTART_ARGUMENT _T("/restart") //wait for the instance that started this one

extern void saveSmartSwitchKeyData();

extern int vLanguage;
extern int vInputType;
extern int vFreeMark;
extern int vCodeTable;
extern int vCheckSpelling;
extern int vUseModernOrthography;
extern int vQuickTelex;
extern int vSwitchKeyStatus;
extern int vRestoreIfWrongSpelling;
extern int vFixRecommendBrowser;
extern int vUseMacro;
extern int vUseMacroInEnglishMode;
extern int vAutoCapsMacro;
extern int vSendKeyStepByStep;
extern int vUseSmartSwitchKey;
extern int vUpperCaseFirstChar;
extern int vUseGrayIcon;
extern int vShowOnStartUp;
extern int vRunWithWindows;
extern int vSupportMetroApp;
extern int vCreateDesktopShortcut;
extern int vRunAsAdmin;
extern int vCheckNewVersion;
extern int vRememberCode;
extern int vOtherLanguage;
extern int vTempOffOpenTyping;
extern int vAutoDetectLanguage;

//gets every key press instead of the engine; returns false for a key it leaves alone
typedef bool (*KeyRecorder)(DWORD vkCode, bool isDown);
extern void setKeyRecorder(KeyRecorder recorder); //NULL to stop
extern int vFixChromiumBrowser;