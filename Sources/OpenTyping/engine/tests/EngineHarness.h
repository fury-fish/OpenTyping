// Drives the real engine the way the platform hooks do and returns the text shown on screen.
#ifndef EngineHarness_h
#define EngineHarness_h

#include "../Engine.h"
#include <cstdio>
#include <map>
#include <string>

int vLanguage = 1, vInputType = vTelex, vFreeMark = 0, vCodeTable = 0, vCheckSpelling = 1, vUseModernOrthography = 0,
    vQuickTelex = 0, vSwitchKeyStatus = 0, vRestoreIfWrongSpelling = 1, vFixRecommendBrowser = 0, vUseMacro = 0,
    vUseMacroInEnglishMode = 0, vAutoCapsMacro = 0, vSendKeyStepByStep = 0, vUseSmartSwitchKey = 0,
    vUpperCaseFirstChar = 0, vTempOffSpelling = 0, vAllowConsonantZFWJ = 1, vQuickStartConsonant = 0,
    vQuickEndConsonant = 0, vRememberCode = 0, vOtherLanguage = 0, vTempOffOpenTyping = 0, vAutoDetectLanguage = 0;

static int failures = 0;

static std::string printable(std::string text) {
    for (size_t p; (p = text.find('\0')) != std::string::npos;) text.replace(p, 1, "<NUL>");
    return text;
}
static std::string toText(const std::string& value) { return printable(value); }
static std::string toText(long long value) { return std::to_string(value); }

#define CHECK_EQ(actual, expected) do { auto a_ = (actual); decltype(a_) e_ = (expected); if (!(a_ == e_)) { failures++; \
    printf("%s:%d FAIL %s\n    got      '%s'\n    expected '%s'\n", __FILE__, __LINE__, #actual, toText(a_).c_str(), toText(e_).c_str()); } } while (0)
#define CHECK(condition) do { if (!(condition)) { failures++; printf("%s:%d FAIL %s\n", __FILE__, __LINE__, #condition); } } while (0)

static vKeyHookState* hook = (vKeyHookState*)vKeyInit();
static std::wstring screen;

static void eraseFromScreen(int count) {
    while (count-- > 0 && !screen.empty()) screen.pop_back();
}

static void showOnScreen(const Uint32& data) {
    screen += (data & (CHAR_CODE_MASK | PURE_CHARACTER_MASK)) ? (wchar_t)(data & 0xFFFF) : (wchar_t)keyCodeToCharacter(data);
}

static void applyHookResult() {
    eraseFromScreen(hook->backspaceCount);
    for (int n = hook->newCharCount - 1; n >= 0; n--) showOnScreen(hook->charData[n]);
}

static void pressKey(char c) {
    if (c == '~') {
        if (vFlipLastWord()) applyHookResult();
        return;
    }
    static std::map<char, Uint32> keys;
    if (keys.empty()) {
        for (Uint32 code = 0; code < 128; code++) {
            if (keyCodeToCharacter(code)) keys[(char)keyCodeToCharacter(code)] = code;
            if (keyCodeToCharacter(code | CAPS_MASK)) keys[(char)keyCodeToCharacter(code | CAPS_MASK)] = code | CAPS_MASK;
        }
        keys[' '] = KEY_SPACE;
        keys['<'] = KEY_DELETE;
    }
    const Uint32 key = keys.at(c);
    vKeyHandleEvent(vKeyEvent::Keyboard, vKeyEventState::KeyDown, (Uint16)key, key & CAPS_MASK ? 1 : 0);
    if (hook->code == vDoNothing) {
        if (c == '<') eraseFromScreen(1);
        else screen += (wchar_t)c;
        return;
    }
    if (hook->code == vReplaceMaro) {
        eraseFromScreen(hook->backspaceCount);
        for (const Uint32& data : hook->macroData) showOnScreen(data);
        screen += (wchar_t)c;
        return;
    }
    applyHookResult();
    if (hook->code == vRestore || hook->code == vRestoreAndStartNewSession) screen += (wchar_t)c;
    if (hook->code == vRestoreAndStartNewSession) startNewSession();
}

static void clickMouse() { vKeyHandleEvent(vKeyEvent::Mouse, vKeyEventState::MouseDown, 0); }

// '<' is Backspace, '~' flips the last word, upper case letters are typed with Shift
static std::string typeKeys(const std::string& keys) {
    clickMouse();
    screen.clear();
    for (char c : keys) pressKey(c);
    return std::wstring_convert<std::codecvt_utf8<wchar_t>>().to_bytes(screen);
}

static int finishTests() {
    printf("%s: %s\n", failures ? "FAILED" : "ok", getprogname());
    return failures != 0;
}

#endif /* EngineHarness_h */
