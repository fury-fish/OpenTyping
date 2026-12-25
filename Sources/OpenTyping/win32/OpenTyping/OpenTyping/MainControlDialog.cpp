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
#include "MainControlDialog.h"
#include "AppDelegate.h"
#include "SwitchKey.h"
#include <windowsx.h>

#define CLIENT_WIDTH 700
#define CLIENT_HEIGHT 548
#define SIDEBAR_WIDTH 180
#define PANE_MARGIN 20
#define CARD_PADDING 16
#define CARD_RADIUS 8
#define ROW_HEIGHT 40
#define HELP_ROW_HEIGHT 54
#define BUTTON_HEIGHT 28
#define CONTROL_WIDTH 200

enum ControlId {
	ID_SIDEBAR = 2000, ID_VIETNAMESE, ID_ENGLISH, ID_INPUT_TYPE, ID_CODE_TABLE, ID_SWITCH_KEY, ID_SWITCH_KEY_HELP, ID_BEEP,
	ID_MACRO_TABLE, ID_RESET, ID_CHECK_UPDATE, ID_SOURCE_CODE, ID_ORIGINAL_AUTHOR, ID_ABOUT_ICON, ID_STATIC,
	ID_FIRST_OPTION = 2100
};

/// An on/off option: saved under `key`, and used by the engine right away.
struct SettingsOption {
	LPCTSTR title;
	LPCTSTR help;
	int* value;
	LPCTSTR key;
	bool isInverted; //on when the value is 0
	const int* parent; //can only be changed while the parent is on
	void (*onChanged)();
};

#define OPTION_VALUE(VALUE) &VALUE, _T(#VALUE)

static void onSpellingChanged() { vSetCheckSpelling(); }
static void onRunWithWindowsChanged() { OpenTypingHelper::registerRunOnStartup(vRunWithWindows); }
static void onRunAsAdminChanged() { AppDelegate::getInstance()->onRunAsAdminChanged(); }
static void onDesktopShortcutChanged() { if (vCreateDesktopShortcut) OpenTypingManager::createDesktopShortcut(); }

static const SettingsOption
	AUTO_DETECT = { _T("Tự nhận diện tiếng Anh/Việt"), _T("Giữ từ tiếng Anh khi gõ Telex. Chạm Ctrl phải để đổi lại từ vừa gõ."), OPTION_VALUE(vAutoDetectLanguage) },
	SMART_SWITCH = { _T("Nhớ chế độ gõ theo ứng dụng"), NULL, OPTION_VALUE(vUseSmartSwitchKey) },

	SPELLING = { _T("Kiểm tra chính tả"), _T("Hạn chế bỏ dấu sai trên từ không phải tiếng Việt"), OPTION_VALUE(vCheckSpelling), false, NULL, onSpellingChanged },
	RESTORE = { _T("Tự khôi phục phím với từ sai"), NULL, OPTION_VALUE(vRestoreIfWrongSpelling), false, &vCheckSpelling },
	ALLOW_ZFWJ = { _T("Cho phép z, w, j, f làm phụ âm đầu"), NULL, OPTION_VALUE(vAllowConsonantZFWJ), false, &vCheckSpelling },
	TEMP_OFF_SPELLING = { _T("Tạm tắt bằng phím Ctrl"), _T("Cho các từ như Đắk Lắk, Krông"), OPTION_VALUE(vTempOffSpelling), false, &vCheckSpelling },
	MODERN_ORTHOGRAPHY = { _T("Đặt dấu oà, uý"), _T("Thay vì òa, úy"), OPTION_VALUE(vUseModernOrthography) },
	UPPERCASE_FIRST = { _T("Viết hoa chữ cái đầu câu"), NULL, OPTION_VALUE(vUpperCaseFirstChar) },

	MACRO = { _T("Cho phép gõ tắt"), NULL, OPTION_VALUE(vUseMacro) },
	MACRO_IN_ENGLISH = { _T("Dùng cả khi gõ tiếng Anh"), NULL, OPTION_VALUE(vUseMacroInEnglishMode), false, &vUseMacro },
	MACRO_AUTO_CAPS = { _T("Tự viết hoa theo từ gõ tắt"), NULL, OPTION_VALUE(vAutoCapsMacro), false, &vUseMacro },
	QUICK_TELEX = { _T("Phụ âm đôi"), _T("cc→ch, gg→gi, kk→kh, nn→ng, qq→qu, pp→ph, tt→th"), OPTION_VALUE(vQuickTelex) },
	QUICK_START = { _T("Phụ âm đầu"), _T("f→ph, j→gi, w→qu"), OPTION_VALUE(vQuickStartConsonant) },
	QUICK_END = { _T("Phụ âm cuối"), _T("g→ng, h→nh, k→ch"), OPTION_VALUE(vQuickEndConsonant) },

	RUN_WITH_WINDOWS = { _T("Khởi động cùng Windows"), NULL, OPTION_VALUE(vRunWithWindows), false, NULL, onRunWithWindowsChanged },
	SHOW_ON_STARTUP = { _T("Mở cửa sổ này khi khởi động"), NULL, OPTION_VALUE(vShowOnStartUp) },
	CHECK_NEW_VERSION = { _T("Kiểm tra bản mới khi khởi động"), NULL, OPTION_VALUE(vCheckNewVersion) },
	RUN_AS_ADMIN = { _T("Chạy với quyền Admin"), _T("Để gõ được trong game và ứng dụng chạy quyền Admin"), OPTION_VALUE(vRunAsAdmin), false, NULL, onRunAsAdminChanged },
	GRAY_ICON = { _T("Biểu tượng đơn sắc trên khay hệ thống"), NULL, OPTION_VALUE(vUseGrayIcon) },
	DESKTOP_SHORTCUT = { _T("Tạo biểu tượng trên Desktop"), NULL, OPTION_VALUE(vCreateDesktopShortcut), false, NULL, onDesktopShortcutChanged },

	FIX_SUGGESTIONS = { _T("Sửa lỗi gợi ý"), _T("Trên thanh địa chỉ trình duyệt, Excel"), OPTION_VALUE(vFixRecommendBrowser) },
	FIX_CHROMIUM = { _T("Sửa lỗi trên Chromium (beta)"), NULL, OPTION_VALUE(vFixChromiumBrowser), false, &vFixRecommendBrowser },
	USE_CLIPBOARD = { _T("Gửi chữ qua Clipboard"), _T("Chỉ bật với ứng dụng bị lỗi khi gõ. Nội dung đang sao chép sẽ bị thay."), OPTION_VALUE(vSendKeyStepByStep), true },
	METRO = { _T("Hỗ trợ ứng dụng Metro"), NULL, OPTION_VALUE(vSupportMetroApp) },
	REMEMBER_CODE = { _T("Nhớ bảng mã theo ứng dụng"), NULL, OPTION_VALUE(vRememberCode) },
	OTHER_LANGUAGE = { _T("Tắt tiếng Việt khi bàn phím hệ thống khác tiếng Anh"), NULL, OPTION_VALUE(vOtherLanguage), true },
	TEMP_OFF_APP = { _T("Tạm tắt OpenTyping bằng phím Alt"), _T("Cho tới khi bạn gõ từ mới"), OPTION_VALUE(vTempOffOpenTyping) };

//the glyphs are in the icon fonts of Windows 10 and 11
static const struct { LPCTSTR title; LPCTSTR icon; } PANES[PANE_COUNT] = {
	{ _T("Bộ gõ"), L"\xE765" }, { _T("Chính tả"), L"\xE9D5" }, { _T("Gõ tắt"), L"\xE945" },
	{ _T("Hệ thống"), L"\xE713" }, { _T("Nâng cao"), L"\xE90F" }, { _T("Giới thiệu"), L"\xE946" }
};

static SwitchKeyRecorder recorder; //outlives the window: it still holds back the keys that are down
static MainControlDialog* recordingDialog = NULL;

static wstring keyName(const int& key) {
	if (key == VK_SPACE)
		return L"Space";
	return wstring(1, (wchar_t)LOWORD(MapVirtualKey(key, MAPVK_VK_TO_CHAR)));
}

static bool isOn(const SettingsOption& option) {
	return (*option.value != 0) != option.isInverted;
}

static void open(LPCTSTR url) {
	ShellExecute(NULL, _T("open"), url, NULL, NULL, SW_SHOWNORMAL);
}

MainControlDialog::MainControlDialog(const HINSTANCE& hInstance, const int& resourceId)
	: BaseDialog(hInstance, resourceId) {
}

MainControlDialog::~MainControlDialog() {
	stopRecording();
	for (const HGDIOBJ object : { (HGDIOBJ)textFont, (HGDIOBJ)smallFont, (HGDIOBJ)headingFont, (HGDIOBJ)titleFont, (HGDIOBJ)iconFont,
		(HGDIOBJ)windowBrush, (HGDIOBJ)cardBrush })
		DeleteObject(object);
	DestroyIcon(appIcon);
}

/*---------- building the window ----------*/

static HFONT makeFont(const int& height, const int& weight, LPCTSTR face) {
	return CreateFont(-height, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
		CLEARTYPE_QUALITY, DEFAULT_PITCH, face);
}

//NULL when neither Windows 11 nor Windows 10 icons are there
static HFONT makeIconFont(const HWND& hWnd, const int& height) {
	const HDC hdc = GetDC(hWnd);
	HFONT result = NULL;
	for (LPCTSTR face : { _T("Segoe Fluent Icons"), _T("Segoe MDL2 Assets") }) {
		const HFONT font = makeFont(height, FW_NORMAL, face);
		const HGDIOBJ old = SelectObject(hdc, font);
		TCHAR actual[LF_FACESIZE] = { 0 };
		GetTextFace(hdc, LF_FACESIZE, actual);
		SelectObject(hdc, old);
		if (lstrcmpi(face, actual) == 0) {
			result = font;
			break;
		}
		DeleteObject(font);
	}
	ReleaseDC(hWnd, hdc);
	return result;
}

void MainControlDialog::initDialog() {
	SET_DIALOG_ICON(IDI_APP_ICON);
	SetWindowText(hDlg, _T("Cài đặt OpenTyping"));

	const HDC hdc = GetDC(hDlg);
	dpi = GetDeviceCaps(hdc, LOGPIXELSX);
	ReleaseDC(hDlg, hdc);

	textFont = makeFont(scale(14), FW_NORMAL, _T("Segoe UI"));
	smallFont = makeFont(scale(12), FW_NORMAL, _T("Segoe UI"));
	headingFont = makeFont(scale(13), FW_SEMIBOLD, _T("Segoe UI"));
	titleFont = makeFont(scale(20), FW_SEMIBOLD, _T("Segoe UI"));
	iconFont = makeIconFont(hDlg, scale(16));
	appIcon = (HICON)LoadImage(hInstance, MAKEINTRESOURCE(IDI_APP_ICON), IMAGE_ICON, scale(72), scale(72), 0);

	RECT rect = { 0, 0, scale(CLIENT_WIDTH), scale(CLIENT_HEIGHT) };
	AdjustWindowRectEx(&rect, GetWindowLong(hDlg, GWL_STYLE), FALSE, GetWindowLong(hDlg, GWL_EXSTYLE));
	RECT work;
	SystemParametersInfo(SPI_GETWORKAREA, 0, &work, 0);
	const int width = rect.right - rect.left, height = rect.bottom - rect.top;
	SetWindowPos(hDlg, NULL, (work.left + work.right - width) / 2, max(work.top, (work.top + work.bottom - height) / 2), width, height, SWP_NOZORDER);

	loadTheme();
	buildPanes();
	fillData();
	showPane(pane);
	SetFocus(sidebar);
}

void MainControlDialog::loadTheme() {
	theme = SettingsTheme::load();
	DeleteObject(windowBrush);
	DeleteObject(cardBrush);
	windowBrush = CreateSolidBrush(theme.window);
	cardBrush = CreateSolidBrush(theme.card);
	theme.applyToTitleBar(hDlg);
	RedrawWindow(hDlg, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN);
}

void MainControlDialog::buildPanes() {
	const int top = scale(12), itemHeight = scale(36);
	sidebar = CreateWindow(_T("LISTBOX"), _T("Mục cài đặt"),
		WS_CHILD | WS_VISIBLE | WS_TABSTOP | LBS_NOTIFY | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOINTEGRALHEIGHT,
		scale(8), top, scale(SIDEBAR_WIDTH - 16), itemHeight * PANE_COUNT, hDlg, (HMENU)(INT_PTR)ID_SIDEBAR, hInstance, NULL);
	SendMessage(sidebar, WM_SETFONT, (WPARAM)textFont, FALSE);
	SendMessage(sidebar, LB_SETITEMHEIGHT, 0, itemHeight);
	for (const auto& pane : PANES)
		SendMessage(sidebar, LB_ADDSTRING, 0, (LPARAM)pane.title);

	beginPane(PANE_TYPING);
	beginCard();
	const RECT row = addRow(ROW_HEIGHT + 4);
	const int segment = scale(CONTROL_WIDTH) / 2, buttonTop = (row.top + row.bottom - scale(BUTTON_HEIGHT)) / 2;
	addControl(Look::Label, ID_STATIC, _T("Chế độ gõ"), { row.left, row.top, row.right - 2 * segment, row.bottom });
	addControl(Look::Segment, ID_VIETNAMESE, _T("Tiếng Việt"),
		{ row.right - 2 * segment, buttonTop, row.right - segment, buttonTop + scale(BUTTON_HEIGHT) }, WS_GROUP | WS_TABSTOP);
	addControl(Look::Segment, ID_ENGLISH, _T("English"), { row.right - segment, buttonTop, row.right, buttonTop + scale(BUTTON_HEIGHT) });
	addLabeled(Look::Popup, ID_INPUT_TYPE, _T("Kiểu gõ"), NULL, _T(""), CONTROL_WIDTH);
	addLabeled(Look::Popup, ID_CODE_TABLE, _T("Bảng mã"), NULL, _T(""), CONTROL_WIDTH);
	endCard();
	beginCard(_T("Chuyển Việt / Anh"));
	addLabeled(Look::PushButton, ID_SWITCH_KEY, _T("Phím chuyển"), _T(""), _T(""), CONTROL_WIDTH);
	addControl(Look::Switch, ID_BEEP, _T("Kêu beep khi chuyển"), addRow(ROW_HEIGHT));
	addSwitches({ &AUTO_DETECT, &SMART_SWITCH });
	endCard();

	beginPane(PANE_SPELLING);
	beginCard();
	addSwitches({ &SPELLING, &RESTORE, &ALLOW_ZFWJ, &TEMP_OFF_SPELLING });
	endCard();
	beginCard(_T("Cách viết"));
	addSwitches({ &MODERN_ORTHOGRAPHY, &UPPERCASE_FIRST });
	endCard();

	beginPane(PANE_SHORTCUTS);
	beginCard(_T("Từ gõ tắt của bạn"));
	addSwitches({ &MACRO, &MACRO_IN_ENGLISH, &MACRO_AUTO_CAPS });
	addLabeled(Look::PushButton, ID_MACRO_TABLE, _T("Bảng gõ tắt"), NULL, _T("Mở bảng…"), 120);
	endCard();
	beginCard(_T("Gõ nhanh phụ âm"));
	addSwitches({ &QUICK_TELEX, &QUICK_START, &QUICK_END });
	endCard();

	beginPane(PANE_SYSTEM);
	beginCard(_T("Khởi động"));
	addSwitches({ &RUN_WITH_WINDOWS, &SHOW_ON_STARTUP, &CHECK_NEW_VERSION, &RUN_AS_ADMIN });
	endCard();
	beginCard(_T("Hiển thị"));
	addSwitches({ &GRAY_ICON, &DESKTOP_SHORTCUT });
	endCard();

	beginPane(PANE_ADVANCED);
	beginCard(_T("Sửa lỗi tương thích"));
	addSwitches({ &FIX_SUGGESTIONS, &FIX_CHROMIUM, &USE_CLIPBOARD, &METRO });
	endCard();
	beginCard(_T("Khác"));
	addSwitches({ &REMEMBER_CODE, &OTHER_LANGUAGE, &TEMP_OFF_APP });
	endCard();
	beginCard();
	addLabeled(Look::PushButton, ID_RESET, _T("Khôi phục mặc định"), NULL, _T("Khôi phục…"), 120);
	endCard();

	buildAboutPane();
}

void MainControlDialog::buildAboutPane() {
	pane = PANE_ABOUT;
	const int left = scale(SIDEBAR_WIDTH + PANE_MARGIN), right = scale(CLIENT_WIDTH - PANE_MARGIN);
	const auto addCentered = [&](const Look& look, LPCTSTR text, const int& top, const int& height) {
		addControl(look, ID_STATIC, text, { left, scale(top), right, scale(top + height) }, SS_CENTER);
	};
	addCentered(Look::Title, _T("OpenTyping"), 120, 28);
	addCentered(Look::Label, _T("Bộ gõ tiếng Việt nguồn mở, miễn phí"), 154, 20);
	const wstring version = L"Phiên bản " + OpenTypingHelper::getVersionString() + L", " + _T(__DATE__);
	addCentered(Look::SecondaryLabel, version.c_str(), 178, 18);

	cursorY = scale(204);
	beginCard();
	addLabeled(Look::PushButton, ID_CHECK_UPDATE, _T("Phiên bản mới"), NULL, _T("Kiểm tra…"), 130);
	addLabeled(Look::Link, ID_SOURCE_CODE, _T("Mã nguồn"), NULL, _T("GitHub"), 60);
	endCard();
	addControl(Look::Link, ID_ORIGINAL_AUTHOR, _T("© 2019 Mai Vũ Tuyên (OpenKey) · GPL v3"),
		{ left + scale(90), cursorY + scale(10), right - scale(90), cursorY + scale(34) }, WS_TABSTOP);
	pane = PANE_TYPING;
}

void MainControlDialog::beginPane(const SettingsPane& newPane) {
	pane = newPane;
	cursorY = scale(12);
	const int left = scale(SIDEBAR_WIDTH + PANE_MARGIN);
	addControl(Look::Title, ID_STATIC, PANES[pane].title, { left, cursorY, scale(CLIENT_WIDTH - PANE_MARGIN), cursorY + scale(28) });
	cursorY += scale(28);
}

void MainControlDialog::beginCard(LPCTSTR heading) {
	const int left = scale(SIDEBAR_WIDTH + PANE_MARGIN), right = scale(CLIENT_WIDTH - PANE_MARGIN);
	cursorY += scale(10);
	if (heading) {
		addControl(Look::Heading, ID_STATIC, heading, { left + scale(4), cursorY, right, cursorY + scale(18) });
		cursorY += scale(24);
	}
	cards.push_back({ pane, { left, cursorY, right, cursorY } });
}

//the part of the row inside the padding of the card
RECT MainControlDialog::addRow(const int& height) {
	Card& card = cards.back();
	if (card.rect.bottom > card.rect.top)
		card.separators.push_back(card.rect.bottom);
	const RECT row = { card.rect.left + scale(CARD_PADDING), card.rect.bottom + 1, card.rect.right - scale(CARD_PADDING), card.rect.bottom + scale(height) - 1 };
	card.rect.bottom += scale(height);
	return row;
}

void MainControlDialog::endCard() {
	cursorY = cards.back().rect.bottom;
}

HWND MainControlDialog::addControl(const Look& look, const int& id, LPCTSTR text, const RECT& rect, const DWORD& style, const SettingsOption* option) {
	const bool isStatic = look == Look::Label || look == Look::SecondaryLabel || look == Look::Heading || look == Look::Title;
	const bool isOnCard = !cards.empty() && cards.back().pane == pane && rect.top >= cards.back().rect.top && rect.bottom <= cards.back().rect.bottom;
	DWORD allStyles = WS_CHILD | style;
	if (isStatic)
		allStyles |= SS_NOPREFIX | (look == Look::Label && !(style & SS_CENTER) ? SS_CENTERIMAGE : 0);
	else if (look == Look::Switch)
		allStyles |= WS_TABSTOP | BS_AUTOCHECKBOX;
	else if (look == Look::Segment)
		allStyles |= BS_AUTORADIOBUTTON;
	else
		allStyles |= WS_TABSTOP | BS_PUSHBUTTON | BS_NOTIFY;

	const HWND hWnd = CreateWindow(isStatic ? _T("STATIC") : _T("BUTTON"), text, allStyles, rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top,
		hDlg, (HMENU)(INT_PTR)id, hInstance, NULL);
	const HFONT font = look == Look::Title ? titleFont : look == Look::Heading ? headingFont
		: look == Look::SecondaryLabel || id == ID_ORIGINAL_AUTHOR ? smallFont : textFont;
	SendMessage(hWnd, WM_SETFONT, (WPARAM)font, FALSE);
	controls.push_back({ hWnd, pane, look, isOnCard, option });
	return hWnd;
}

void MainControlDialog::addSwitches(const vector<const SettingsOption*>& options) {
	for (const SettingsOption* option : options)
		addSwitch(option);
}

void MainControlDialog::addSwitch(const SettingsOption* option) {
	//the text is what a screen reader says, so the explanation is part of it
	const wstring text = option->help ? wstring(option->title) + L"\n" + option->help : option->title;
	const RECT row = addRow(option->help ? HELP_ROW_HEIGHT : ROW_HEIGHT);
	addControl(Look::Switch, ID_FIRST_OPTION + (int)controls.size(), text.c_str(), row, 0, option);
}

HWND MainControlDialog::addLabeled(const Look& look, const int& id, LPCTSTR label, LPCTSTR help, LPCTSTR text, const int& width) {
	const RECT row = addRow(help ? HELP_ROW_HEIGHT : ROW_HEIGHT + 4);
	const int left = row.right - scale(width), top = (row.top + row.bottom - scale(BUTTON_HEIGHT)) / 2;
	if (help) {
		addControl(Look::Label, ID_STATIC, label, { row.left, row.top + scale(7), left, row.top + scale(27) });
		addControl(Look::SecondaryLabel, ID_SWITCH_KEY_HELP, help, { row.left, row.top + scale(28), left, row.top + scale(46) });
	} else {
		addControl(Look::Label, ID_STATIC, label, { row.left, row.top, left, row.bottom });
	}
	return addControl(look, id, text, { left, top, row.right, top + scale(BUTTON_HEIGHT) });
}

/*---------- showing the settings ----------*/

void MainControlDialog::showPane(const SettingsPane& newPane) {
	stopRecording();
	pane = newPane;
	SendMessage(sidebar, LB_SETCURSEL, pane, 0);
	for (const Control& control : controls)
		ShowWindow(control.hWnd, control.pane == pane ? SW_SHOW : SW_HIDE);
	InvalidateRect(hDlg, NULL, FALSE);
}

void MainControlDialog::showAbout() {
	showPane(PANE_ABOUT);
}

MainControlDialog::Control* MainControlDialog::find(const HWND& hWnd) {
	for (Control& control : controls) {
		if (control.hWnd == hWnd)
			return &control;
	}
	return NULL;
}

void MainControlDialog::setText(const int& id, const wstring& text) {
	const HWND hWnd = GetDlgItem(hDlg, id);
	TCHAR current[256];
	GetWindowText(hWnd, current, 256);
	if (text != current)
		SetWindowText(hWnd, text.c_str());
	InvalidateRect(hWnd, NULL, FALSE);
}

static LPCTSTR itemAt(const vector<LPCTSTR>& items, const int& index) {
	return index >= 0 && index < (int)items.size() ? items[index] : _T("");
}

void MainControlDialog::fillData() {
	SendDlgItemMessage(hDlg, ID_VIETNAMESE, BM_SETCHECK, vLanguage ? BST_CHECKED : BST_UNCHECKED, 0);
	SendDlgItemMessage(hDlg, ID_ENGLISH, BM_SETCHECK, vLanguage ? BST_UNCHECKED : BST_CHECKED, 0);
	setText(ID_INPUT_TYPE, itemAt(OpenTypingManager::getInputType(), vInputType));
	setText(ID_CODE_TABLE, itemAt(OpenTypingManager::getTableCode(), vCodeTable));
	SendDlgItemMessage(hDlg, ID_BEEP, BM_SETCHECK, HAS_BEEP(vSwitchKeyStatus) ? BST_CHECKED : BST_UNCHECKED, 0);
	if (recordingDialog != this) {
		setText(ID_SWITCH_KEY, SwitchKey::label(vSwitchKeyStatus, keyName(GET_SWITCH_KEY(vSwitchKeyStatus))));
		setText(ID_SWITCH_KEY_HELP, L"Bấm vào rồi gõ tổ hợp phím mới");
	}

	for (const Control& control : controls) {
		if (!control.option)
			continue;
		SendMessage(control.hWnd, BM_SETCHECK, isOn(*control.option) ? BST_CHECKED : BST_UNCHECKED, 0);
		EnableWindow(control.hWnd, !control.option->parent || *control.option->parent);
	}

	const bool isCheckingUpdate = AppDelegate::getInstance()->isCheckingUpdate();
	setText(ID_CHECK_UPDATE, isCheckingUpdate ? L"Đang kiểm tra…" : L"Kiểm tra…");
	EnableWindow(GetDlgItem(hDlg, ID_CHECK_UPDATE), !isCheckingUpdate);
}

/*---------- drawing ----------*/

void MainControlDialog::paint() {
	PAINTSTRUCT ps;
	const HDC target = BeginPaint(hDlg, &ps);
	{
		RECT client;
		GetClientRect(hDlg, &client);
		PaintBuffer buffer(target, client);
		const HDC hdc = buffer.dc();
		FillRect(hdc, &client, windowBrush);

		const RECT sidebarRect = { 0, 0, scale(SIDEBAR_WIDTH), client.bottom };
		SetDCBrushColor(hdc, theme.sidebar);
		FillRect(hdc, &sidebarRect, (HBRUSH)GetStockObject(DC_BRUSH));
		const RECT edge = { sidebarRect.right - 1, 0, sidebarRect.right, client.bottom };
		SetDCBrushColor(hdc, theme.border);
		FillRect(hdc, &edge, (HBRUSH)GetStockObject(DC_BRUSH));

		for (const Card& card : cards) {
			if (card.pane != pane)
				continue;
			fillRoundRect(hdc, card.rect, scale(CARD_RADIUS), theme.card, theme.border);
			for (const int y : card.separators) {
				const RECT line = { card.rect.left + scale(CARD_PADDING), y, card.rect.right - scale(CARD_PADDING), y + 1 };
				FillRect(hdc, &line, (HBRUSH)GetStockObject(DC_BRUSH));
			}
		}
		if (pane == PANE_ABOUT) {
			const int size = scale(72), middle = scale((SIDEBAR_WIDTH + CLIENT_WIDTH) / 2);
			DrawIconEx(hdc, middle - size / 2, scale(36), appIcon, size, size, 0, NULL, DI_NORMAL);
		}
	}
	EndPaint(hDlg, &ps);
}

static void drawLine(const HDC& hdc, const wstring& text, RECT rect, const HFONT& font, const COLORREF& color, const UINT& align = DT_LEFT) {
	const HGDIOBJ old = SelectObject(hdc, font);
	SetTextColor(hdc, color);
	SetBkMode(hdc, TRANSPARENT);
	DrawText(hdc, text.c_str(), -1, &rect, align | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
	SelectObject(hdc, old);
}

void MainControlDialog::drawSwitch(const HDC& hdc, RECT rect, const Control& control, const bool& isOn, const bool& isHot, const bool& isEnabled) {
	const int trackWidth = scale(40), trackHeight = scale(20), inset = scale(2);
	RECT track = { rect.right - trackWidth - inset, (rect.top + rect.bottom - trackHeight) / 2, rect.right - inset, 0 };
	track.bottom = track.top + trackHeight;
	const COLORREF onColor = isEnabled ? theme.accent : theme.disabledText;
	const COLORREF offBorder = isEnabled ? theme.switchBorder : theme.disabledText;
	fillRoundRect(hdc, track, trackHeight / 2 - 1, isOn ? onColor : isHot ? theme.controlHot : theme.control, isOn ? onColor : offBorder);
	const int knob = scale(12), gap = (trackHeight - knob) / 2;
	const int knobLeft = isOn ? track.right - gap - knob : track.left + gap;
	const COLORREF knobColor = isOn ? (isEnabled ? theme.onAccent : theme.card) : offBorder;
	fillRoundRect(hdc, { knobLeft, track.top + gap, knobLeft + knob, track.top + gap + knob }, knob / 2 - 1, knobColor, knobColor);

	wstring title(GetWindowTextLength(control.hWnd) + 1, 0);
	title.resize(GetWindowText(control.hWnd, &title[0], (int)title.size()));
	const size_t newLine = title.find(L'\n');
	rect.right = track.left - scale(8);
	const COLORREF titleColor = isEnabled ? theme.text : theme.disabledText;
	if (newLine == wstring::npos) {
		drawLine(hdc, title, rect, textFont, titleColor);
		return;
	}
	const RECT first = { rect.left, rect.top + scale(7), rect.right, rect.top + scale(27) };
	const RECT second = { rect.left, rect.top + scale(28), rect.right, rect.top + scale(46) };
	drawLine(hdc, title.substr(0, newLine), first, textFont, titleColor);
	drawLine(hdc, title.substr(newLine + 1), second, smallFont, isEnabled ? theme.secondaryText : theme.disabledText);
}

void MainControlDialog::drawControl(NMCUSTOMDRAW* draw, const Control& control) {
	RECT rect;
	GetClientRect(control.hWnd, &rect);
	PaintBuffer buffer(draw->hdc, rect);
	const HDC hdc = buffer.dc();
	FillRect(hdc, &rect, control.isOnCard ? cardBrush : windowBrush);

	const bool isEnabled = IsWindowEnabled(control.hWnd) != FALSE;
	const bool isHot = isEnabled && (draw->uItemState & (CDIS_HOT | CDIS_SELECTED));
	const bool isChecked = SendMessage(control.hWnd, BM_GETCHECK, 0, 0) == BST_CHECKED;
	const bool hasFocus = GetFocus() == control.hWnd && !(SendMessage(control.hWnd, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS);
	const COLORREF textColor = isEnabled ? theme.text : theme.disabledText;

	wstring text(GetWindowTextLength(control.hWnd) + 1, 0);
	text.resize(GetWindowText(control.hWnd, &text[0], (int)text.size()));

	switch (control.look) {
	case Look::Switch:
		drawSwitch(hdc, rect, control, isChecked, isHot, isEnabled);
		break;
	case Look::Segment: {
		const COLORREF fill = isChecked ? theme.accent : isHot ? theme.controlHot : theme.control;
		fillRoundRect(hdc, rect, scale(4), fill, isChecked ? theme.accent : theme.border);
		drawLine(hdc, text, rect, textFont, isChecked ? theme.onAccent : textColor, DT_CENTER);
		break;
	}
	case Look::Link:
		drawLine(hdc, text, rect, control.isOnCard ? textFont : smallFont, control.isOnCard ? theme.accent : theme.secondaryText,
			control.isOnCard ? DT_RIGHT : DT_CENTER);
		break;
	default: {
		const bool isRecording = recordingDialog == this && GetDlgCtrlID(control.hWnd) == ID_SWITCH_KEY;
		fillRoundRect(hdc, rect, scale(4), isHot ? theme.controlHot : theme.control, isRecording ? theme.accent : theme.border);
		RECT textRect = { rect.left + scale(10), rect.top, rect.right - scale(10), rect.bottom };
		if (control.look == Look::Popup) {
			//a chevron: down is where the list opens
			const int x = textRect.right - scale(4), y = (rect.top + rect.bottom) / 2 + scale(2), size = scale(4);
			const HPEN pen = CreatePen(PS_SOLID, max(1, scale(1)), theme.secondaryText);
			const HGDIOBJ old = SelectObject(hdc, pen);
			const POINT chevron[] = { { x - size, y - size }, { x, y }, { x + size + 1, y - size - 1 } };
			Polyline(hdc, chevron, 3);
			SelectObject(hdc, old);
			DeleteObject(pen);
			textRect.right = x - size - scale(4);
		}
		drawLine(hdc, text, textRect, textFont, textColor, control.look == Look::Popup ? DT_LEFT : DT_CENTER);
	}
	}
	if (hasFocus) {
		SetTextColor(hdc, theme.text);
		SetBkColor(hdc, theme.card);
		DrawFocusRect(hdc, &rect);
	}
}

void MainControlDialog::drawSidebarItem(const DRAWITEMSTRUCT& item) {
	if (item.itemID >= PANE_COUNT)
		return;
	PaintBuffer buffer(item.hDC, item.rcItem);
	const HDC hdc = buffer.dc();
	SetDCBrushColor(hdc, theme.sidebar);
	FillRect(hdc, &item.rcItem, (HBRUSH)GetStockObject(DC_BRUSH));

	const bool isSelected = (item.itemState & ODS_SELECTED) != 0;
	RECT rect = { item.rcItem.left, item.rcItem.top + scale(1), item.rcItem.right, item.rcItem.bottom - scale(1) };
	if (isSelected)
		fillRoundRect(hdc, rect, scale(5), theme.accent, theme.accent);
	const COLORREF color = isSelected ? theme.onAccent : theme.text;
	rect.left += scale(10);
	if (iconFont) {
		drawLine(hdc, PANES[item.itemID].icon, rect, iconFont, isSelected ? theme.onAccent : theme.accent);
		rect.left += scale(28);
	}
	drawLine(hdc, PANES[item.itemID].title, rect, textFont, color);
	if ((item.itemState & ODS_FOCUS) && !(item.itemState & ODS_NOFOCUSRECT)) {
		SetTextColor(hdc, theme.text);
		SetBkColor(hdc, theme.sidebar);
		DrawFocusRect(hdc, &item.rcItem);
	}
}

/*---------- events ----------*/

INT_PTR MainControlDialog::eventProc(HWND hDlg, UINT uMsg, WPARAM wParam, LPARAM lParam) {
	switch (uMsg) {
	case WM_INITDIALOG:
		this->hDlg = hDlg;
		initDialog();
		return FALSE; //the focus is set
	case WM_COMMAND:
		onCommand(LOWORD(wParam), HIWORD(wParam), (HWND)lParam);
		return TRUE; //this may be deleted here
	case WM_NOTIFY: {
		const Control* control = find(((LPNMHDR)lParam)->hwndFrom);
		if (!control || ((LPNMHDR)lParam)->code != NM_CUSTOMDRAW)
			return FALSE;
		LRESULT result = CDRF_DODEFAULT;
		NMCUSTOMDRAW* draw = (NMCUSTOMDRAW*)lParam;
		if (draw->dwDrawStage == CDDS_PREERASE || draw->dwDrawStage == CDDS_PREPAINT) {
			drawControl(draw, *control);
			result = CDRF_SKIPDEFAULT;
		}
		SetWindowLongPtr(hDlg, DWLP_MSGRESULT, result);
		return TRUE;
	}
	case WM_CTLCOLORLISTBOX:
		SetDCBrushColor((HDC)wParam, theme.sidebar);
		return (INT_PTR)GetStockObject(DC_BRUSH);
	case WM_CTLCOLORSTATIC:
	case WM_CTLCOLORBTN: {
		const Control* control = find((HWND)lParam);
		if (!control)
			return FALSE;
		const bool isSecondary = control->look == Look::SecondaryLabel;
		SetTextColor((HDC)wParam, isSecondary ? theme.secondaryText : theme.text);
		SetBkColor((HDC)wParam, control->isOnCard ? theme.card : theme.window);
		return (INT_PTR)(control->isOnCard ? cardBrush : windowBrush);
	}
	case WM_DRAWITEM:
		drawSidebarItem(*(const DRAWITEMSTRUCT*)lParam);
		return TRUE;
	case WM_ERASEBKGND:
		return TRUE;
	case WM_PAINT:
		paint();
		return TRUE;
	case WM_SETTINGCHANGE:
	case WM_SYSCOLORCHANGE:
		loadTheme();
		return FALSE;
	}
	return FALSE;
}

void MainControlDialog::onCommand(const int& id, const int& code, const HWND& hWnd) {
	AppDelegate* app = AppDelegate::getInstance();
	if (id == ID_SIDEBAR) {
		if (code == LBN_SELCHANGE)
			showPane((SettingsPane)SendMessage(sidebar, LB_GETCURSEL, 0, 0));
		return;
	}
	if (id == ID_SWITCH_KEY && code == BN_KILLFOCUS) {
		stopRecording();
		return;
	}
	if (code != BN_CLICKED)
		return;

	switch (id) {
	case IDCANCEL:
		app->closeDialog(this); //deletes this
		return;
	case ID_VIETNAMESE:
	case ID_ENGLISH:
		if ((id == ID_VIETNAMESE) != (vLanguage != 0)) {
			app->onToggleVietnamese();
			SystemTrayHelper::updateData();
		}
		return;
	case ID_INPUT_TYPE:
		onPopup(hWnd, OpenTypingManager::getInputType(), vInputType, &AppDelegate::onInputType);
		return;
	case ID_CODE_TABLE:
		onPopup(hWnd, OpenTypingManager::getTableCode(), vCodeTable, &AppDelegate::onTableCode);
		return;
	case ID_SWITCH_KEY:
		recordingDialog == this ? stopRecording() : startRecording();
		return;
	case ID_BEEP:
		APP_SET_DATA(vSwitchKeyStatus, SendMessage(hWnd, BM_GETCHECK, 0, 0) == BST_CHECKED
			? vSwitchKeyStatus | SwitchKey::BEEP : vSwitchKeyStatus & ~SwitchKey::BEEP);
		return;
	case ID_MACRO_TABLE:
		app->onMacroTable();
		return;
	case ID_RESET:
		onReset();
		return;
	case ID_CHECK_UPDATE:
		app->checkUpdate(false);
		fillData();
		return;
	case ID_SOURCE_CODE:
		open(_T("https://github.com/fury-fish/OpenTyping"));
		return;
	case ID_ORIGINAL_AUTHOR:
		open(_T("https://github.com/tuyenvm/OpenKey"));
		return;
	}
	const Control* control = find(hWnd);
	if (control && control->option)
		onSwitch(*control->option);
}

void MainControlDialog::onSwitch(const SettingsOption& option) {
	*option.value = *option.value ? 0 : 1;
	OpenTypingHelper::setRegInt(option.key, *option.value);
	fillData();
	SystemTrayHelper::updateData();
	if (option.onChanged)
		option.onChanged();
}

void MainControlDialog::onPopup(const HWND& hButton, const vector<LPCTSTR>& items, const int& selected, void (AppDelegate::*onSelected)(const int&)) {
	const HMENU menu = CreatePopupMenu();
	for (size_t i = 0; i < items.size(); ++i)
		AppendMenu(menu, MF_STRING | ((int)i == selected ? MF_CHECKED : 0), i + 1, items[i]);
	RECT rect;
	GetWindowRect(hButton, &rect);
	const int choice = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_NONOTIFY, rect.left, rect.bottom, 0, hDlg, NULL);
	DestroyMenu(menu);
	if (choice > 0) {
		(AppDelegate::getInstance()->*onSelected)(choice - 1); //also refreshes this window
		SystemTrayHelper::updateData();
	}
}

void MainControlDialog::onReset() {
	const int answer = MessageBox(hDlg, _T("Bạn có chắc chắn muốn thiết lập lại cấu hình mặc định?"), _T("OpenTyping"), MB_ICONEXCLAMATION | MB_YESNO);
	if (answer == IDYES)
		AppDelegate::getInstance()->onDefaultConfig();
}

/*---------- recording the switch key ----------*/

void MainControlDialog::startRecording() {
	recorder.start(vSwitchKeyStatus);
	recordingDialog = this;
	setKeyRecorder(onRecordedKey);
	setText(ID_SWITCH_KEY, L"Gõ phím…");
	setText(ID_SWITCH_KEY_HELP, L"Esc để hủy, Delete để bỏ phím chuyển");
}

void MainControlDialog::stopRecording() {
	if (recordingDialog != this)
		return;
	recordingDialog = NULL;
	recorder.stop();
	if (!recorder.isBusy())
		setKeyRecorder(NULL);
	fillData();
}

bool MainControlDialog::onRecordedKey(DWORD vkCode, bool isDown) {
	const int key = (int)vkCode;
	if (!isDown && !recorder.isSwallowed(key))
		return false; //went down before the recording: its app must see it go up
	const bool isRecording = recordingDialog != NULL;
	const SwitchKeyRecorder::Result result = isDown ? recorder.keyDown(key, keyCodeToCharacter(vkCode) != 0) : recorder.keyUp(key);
	if (!recorder.isBusy())
		setKeyRecorder(NULL);
	if (!isRecording)
		return !isDown || recorder.isSwallowed(key);

	switch (result) {
	case SwitchKeyRecorder::Result::Saved:
		APP_SET_DATA(vSwitchKeyStatus, recorder.savedStatus());
		//fall through
	case SwitchKeyRecorder::Result::Cancelled:
		recordingDialog->stopRecording();
		break;
	case SwitchKeyRecorder::Result::Refused:
		MessageBeep(MB_ICONWARNING);
		recordingDialog->setText(ID_SWITCH_KEY, L"Gõ phím…");
		break;
	default:
		if (recorder.heldModifiers())
			recordingDialog->setText(ID_SWITCH_KEY, SwitchKey::modifiersLabel(recorder.heldModifiers()));
	}
	return true;
}
