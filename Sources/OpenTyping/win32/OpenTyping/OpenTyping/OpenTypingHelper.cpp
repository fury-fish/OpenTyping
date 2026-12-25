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
#include "OpenTypingHelper.h"
#include <stdarg.h>
#include <Urlmon.h>
#include <Shlobj.h>
#include <fstream>
#include <sstream>

#pragma comment(lib, "version.lib")
#pragma comment(lib, "Urlmon.lib")

static BYTE* _regData = 0;

static LPCTSTR sk = TEXT("SOFTWARE\\TuyenMai\\OpenTyping");
static HKEY hKey;
static LPCTSTR _runOnStartupKeyPath = _T("Software\\Microsoft\\Windows\\CurrentVersion\\Run");

static DWORD _cacheProcessId = 0, _tempProcessId = 0;
static HWND _tempWnd;
static TCHAR _exePath[1024] = { 0 };
static LPCTSTR _exeName = _exePath;
static HANDLE _proc;
static string _exeNameUtf8 = "TheOpenTypingProject";
static string _unknownProgram = "UnknownProgram";

int CF_RTF = RegisterClipboardFormat(_T("Rich Text Format"));
int CF_HTML = RegisterClipboardFormat(_T("HTML Format"));
int CF_OPENTYPING = RegisterClipboardFormat(_T("OpenTyping Format"));

void OpenTypingHelper::openTyping() {
	LONG nError = RegOpenKeyEx(HKEY_CURRENT_USER, sk, NULL, KEY_ALL_ACCESS, &hKey);
	if (nError == ERROR_FILE_NOT_FOUND) 	{
		nError = RegCreateKeyEx(HKEY_CURRENT_USER, sk, NULL, NULL, REG_OPTION_NON_VOLATILE, KEY_CREATE_SUB_KEY, NULL, &hKey, NULL);
	}
	if (nError) {
		LOG(L"result %d\n", nError);
	}
}

void OpenTypingHelper::setRegInt(LPCTSTR key, const int & val) {
	openTyping();
	RegSetValueEx(hKey, key, 0, REG_DWORD, (LPBYTE)&val, sizeof(val));
	RegCloseKey(hKey);
}

int OpenTypingHelper::getRegInt(LPCTSTR key, const int & defaultValue) {
	openTyping();
	int val = defaultValue;
	DWORD size = sizeof(val);
	if (ERROR_SUCCESS != RegQueryValueEx(hKey, key, 0, 0, (LPBYTE)&val, &size)) {
		val = defaultValue;
	}
	RegCloseKey(hKey);
	return val;
}

void OpenTypingHelper::setRegBinary(LPCTSTR key, const BYTE * pData, const int & size) {
	openTyping();
	RegSetValueEx(hKey, key, 0, REG_BINARY, pData, size);
	RegCloseKey(hKey);
}

BYTE * OpenTypingHelper::getRegBinary(LPCTSTR key, DWORD& outSize) {
	openTyping();
	if (_regData) {
		delete[] _regData;
		_regData = NULL;
	}
	DWORD size = 0;
	RegQueryValueEx(hKey, key, 0, 0, 0, &size);
	_regData = new BYTE[size];
	if (ERROR_SUCCESS != RegQueryValueEx(hKey, key, 0, 0, _regData, &size)) {
		delete[] _regData;
		_regData = NULL;
	}
	outSize = size;
	RegCloseKey(hKey);
	return _regData;
}

static void runSchtasks(const wstring& arguments) {
	ShellExecute(NULL, NULL, _T("schtasks.exe"), arguments.c_str(), NULL, SW_HIDE);
}

void OpenTypingHelper::registerRunOnStartup(const int& val) {
	const bool useTask = val && vRunAsAdmin && IsUserAnAdmin(); //only an admin may create it
	HKEY runKey;
	if (RegOpenKeyEx(HKEY_CURRENT_USER, _runOnStartupKeyPath, 0, KEY_SET_VALUE, &runKey) == ERROR_SUCCESS) {
		if (val && !useTask) {
			const wstring command = L"\"" + getFullPath() + L"\"";
			RegSetValueEx(runKey, _T("OpenTyping"), 0, REG_SZ, (const BYTE*)command.c_str(), (DWORD)(command.size() + 1) * sizeof(TCHAR));
		} else {
			RegDeleteValue(runKey, _T("OpenTyping"));
		}
		RegCloseKey(runKey);
	}
	if (useTask)
		runSchtasks(L"/create /sc onlogon /tn OpenTyping /rl highest /tr \"\\\"" + getFullPath() + L"\\\"\" /f");
	else if (!val)
		runSchtasks(L"/delete /tn OpenTyping /f");
}

bool OpenTypingHelper::restartAsAdmin() {
	return (INT_PTR)ShellExecute(NULL, _T("runas"), getFullPath().c_str(), RESTART_ARGUMENT, NULL, SW_SHOWNORMAL) > 32;
}

string& OpenTypingHelper::getFrontMostAppExecuteName() {
	_tempWnd = GetForegroundWindow();
	GetWindowThreadProcessId(_tempWnd, &_tempProcessId);
	if (_tempProcessId == _cacheProcessId) {
		return _exeNameUtf8;
	}
	_cacheProcessId = _tempProcessId;
	_exePath[0] = 0;
	_proc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, _tempProcessId); //also works for apps running as admin
	if (_proc) {
		GetProcessImageFileName(_proc, _exePath, 1024);
		CloseHandle(_proc);
	}
	
	_exeName = _tcsrchr(_exePath, '\\');
	if (!_exeName) {
		_exeNameUtf8 = _unknownProgram;
		return _exeNameUtf8;
	}
	++_exeName;
	if (wcscmp(_exeName, _T("OpenTyping64.exe")) == 0 ||
		wcscmp(_exeName, _T("OpenTyping32.exe")) == 0 || 
		wcscmp(_exeName, _T("explorer.exe")) == 0) {
		return _exeNameUtf8;
	}
	int size_needed = WideCharToMultiByte(CP_UTF8, 0, _exeName, (int)lstrlen(_exeName), NULL, 0, NULL, NULL);
	std::string strTo(size_needed, 0);
	WideCharToMultiByte(CP_UTF8, 0, _exeName, (int)lstrlen(_exeName), &strTo[0], size_needed, NULL, NULL);
	_exeNameUtf8 = strTo;
	//LOG(L"%s\n", utf8ToWideString(_exeNameUtf8).c_str());
	return _exeNameUtf8;
}

string & OpenTypingHelper::getLastAppExecuteName() {
	if (!vUseSmartSwitchKey)
		return getFrontMostAppExecuteName();
	return _exeNameUtf8;
}

wstring OpenTypingHelper::getFullPath() {
	HMODULE hModule = GetModuleHandle(NULL);
	TCHAR path[MAX_PATH];
	GetModuleFileName(hModule, path, MAX_PATH);
	wstring rs(path);
	return rs;
}

static void setClipboardFormat(const int& type, const void* data, const size_t& bytes) {
	HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, bytes);
	if (!hMem)
		return;
	memcpy(GlobalLock(hMem), data, bytes);
	GlobalUnlock(hMem);
	if (!SetClipboardData(type, hMem)) //the clipboard owns it only when this works
		GlobalFree(hMem);
}

void OpenTypingHelper::setClipboardText(LPCTSTR data, const int & len, const int& type) {
	if (!OpenClipboard(0))
		return;
	EmptyClipboard();
	setClipboardFormat(type, data, len * sizeof(WCHAR));
	CloseClipboard();
}

bool OpenTypingHelper::quickConvert() {
	//read data from clipboard
	//support Unicode raw string and HTML

	if (!OpenClipboard(nullptr)) {
		return false;
	}

	string dataHTML;
	wstring dataUnicode;

	//HTML
	HANDLE hData = GetClipboardData(CF_HTML);
	const char* pHTML = hData ? static_cast<const char*>(GlobalLock(hData)) : NULL;
	if (pHTML) {
		dataHTML = convertUtil(pHTML);
		GlobalUnlock(hData);
	}

	//UNICODE
	hData = GetClipboardData(CF_UNICODETEXT);
	const wchar_t* pUnicode = hData ? static_cast<const wchar_t*>(GlobalLock(hData)) : NULL;
	if (pUnicode) {
		dataUnicode = utf8ToWideString(convertUtil(wideStringToUtf8(pUnicode)));
		GlobalUnlock(hData);
	}

	//nothing to convert: keep what is there, such as a picture
	const bool hasText = !dataHTML.empty() || !dataUnicode.empty();
	if (hasText) {
		EmptyClipboard();
		if (!dataHTML.empty())
			setClipboardFormat(CF_HTML, dataHTML.c_str(), dataHTML.size() + 1);
		if (!dataUnicode.empty())
			setClipboardFormat(CF_UNICODETEXT, dataUnicode.c_str(), (dataUnicode.size() + 1) * sizeof(wchar_t));
	}
	CloseClipboard();
	return hasText;
}

DWORD OpenTypingHelper::getVersionNumber() {
	// get the filename of the executable containing the version resource
	TCHAR szFilename[MAX_PATH + 1] = { 0 };
	if (GetModuleFileName(NULL, szFilename, MAX_PATH) == 0) {
		return 0;
	}

	// allocate a block of memory for the version info
	DWORD dummy;
	UINT dwSize = GetFileVersionInfoSize(szFilename, &dummy);
	if (dwSize == 0) {
		return 0;
	}
	std::vector<BYTE> data(dwSize);

	// load the version info
	if (!GetFileVersionInfo(szFilename, NULL, dwSize, &data[0])) {
		return 0;
	}

	LPBYTE lpBuffer = NULL;

	if (VerQueryValue(&data[0], _T("\\"), (VOID FAR * FAR*) & lpBuffer, &dwSize)) {
		if (dwSize) {
			VS_FIXEDFILEINFO* verInfo = (VS_FIXEDFILEINFO*)lpBuffer;
			if (verInfo->dwSignature == 0xfeef04bd) {
				return ((verInfo->dwFileVersionMS >> 16) & 0xffff) |
					(((verInfo->dwFileVersionMS >> 0) & 0xffff) << 8) |
					(((verInfo->dwFileVersionLS >> 16) & 0xffff) << 16);
			}
		}
	}

	return 0;
}

wstring OpenTypingHelper::getVersionString() {
	TCHAR versionBuffer[MAX_PATH];
	DWORD ver = getVersionNumber();
	wsprintfW(versionBuffer, _T("%d.%d.%d"), ver & 0xFF, (ver>>8) & 0xFF, (ver >> 16) & 0xFF);
	return wstring(versionBuffer);
}

wstring OpenTypingHelper::getContentOfUrl(LPCTSTR url){
	WCHAR directory[MAX_PATH];
	if (!GetTempPath(MAX_PATH, directory)) //GetTempPath2 is missing on older Windows, and the app would not start there
		return L"";
	const wstring path = wstring(directory) + L"_OpenTyping.tempf";
	HRESULT res = URLDownloadToFile(NULL, url, path.c_str(), 0, NULL);
	
	if (res == S_OK) {
		std::wifstream t(path.c_str());
		std::wstringstream buffer;
		buffer << t.rdbuf();
		t.close();
		DeleteFile(path.c_str());
		return buffer.str();
	}
	return L"";
}