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
#include <set>
#include <string>

//The language switch shortcut, as the keyboard hook reads it:
//byte 0: virtual key, 0xFE for none; 0x100 Ctrl; 0x200 Alt; 0x400 Win; 0x800 Shift; 0x8000 beep; byte 3: virtual key again
namespace SwitchKey {
	constexpr int CTRL = 0x100, ALT = 0x200, WIN = 0x400, SHIFT = 0x800, BEEP = 0x8000;
	constexpr int NO_KEY = 0xFE;
	constexpr int DEFAULT_STATUS = 0x5A00025A; //Alt + Z

	inline int withKey(int status, int key) {
		return (int)(((unsigned)status & 0x00FFFF00u) | ((unsigned)key << 24) | (unsigned)key);
	}

	inline std::wstring modifiersLabel(int modifiers) {
		std::wstring label;
		const struct { int bit; const wchar_t* name; } all[] = { { CTRL, L"Ctrl" }, { ALT, L"Alt" }, { SHIFT, L"Shift" }, { WIN, L"Win" } };
		for (const auto& modifier : all) {
			if (modifiers & modifier.bit)
				label += (label.empty() ? L"" : L" + ") + std::wstring(modifier.name);
		}
		return label;
	}

	//keyName: the text of the key in byte 0
	inline std::wstring label(int status, const std::wstring& keyName) {
		std::wstring label = modifiersLabel(status);
		if ((status & 0xFF) != NO_KEY)
			label += (label.empty() ? L"" : L" + ") + keyName;
		return label.empty() ? L"Không dùng" : label;
	}

	//false when the shortcut would get in the way of typing
	inline bool record(int& status, int modifiers, int key, bool isSpace, bool isCharacter) {
		if (!modifiers)
			return false;
		if (key != NO_KEY && !isSpace && (!isCharacter || modifiers == SHIFT))
			return false;
		status = withKey((status & BEEP) | modifiers, key);
		return true;
	}
}

//Gets every key while the user presses a new shortcut, and keeps them from the engine and the other apps
class SwitchKeyRecorder {
public:
	enum class Result { Recording, Refused, Saved, Cancelled, Ignored };
	enum : int { KEY_CANCEL = 0x1B, KEY_BACKSPACE = 0x08, KEY_FORWARD_DELETE = 0x2E, KEY_SPACE_BAR = 0x20 };

	void start(int current) {
		status = current;
		isRecording = true;
		held = 0;
	}

	void stop() { isRecording = false; }
	int savedStatus() const { return status; }
	int heldModifiers() const { return held; }

	//the keys pressed so far must be let go before anyone else gets keys again, or they see a key up without its key down
	bool isBusy() const { return isRecording || !swallowed.empty(); }
	bool isSwallowed(int key) const { return swallowed.count(key) != 0; }

	Result keyDown(int key, bool isCharacter) {
		if (!isRecording)
			return Result::Ignored;
		const bool isRepeat = !swallowed.insert(key).second;
		if (isRepeat)
			return Result::Recording;
		const int modifier = modifierOf(key);
		if (modifier) {
			held = downModifiers();
			return Result::Recording;
		}
		held = 0;
		const int modifiers = downModifiers();
		if (!modifiers && key == KEY_CANCEL) {
			stop();
			return Result::Cancelled;
		}
		if (!modifiers && (key == KEY_BACKSPACE || key == KEY_FORWARD_DELETE)) {
			status = SwitchKey::withKey(status & SwitchKey::BEEP, SwitchKey::NO_KEY);
			stop();
			return Result::Saved;
		}
		if (!SwitchKey::record(status, modifiers, key, key == KEY_SPACE_BAR, isCharacter))
			return Result::Refused;
		stop();
		return Result::Saved;
	}

	//only for a swallowed key
	Result keyUp(int key) {
		swallowed.erase(key);
		if (!isRecording)
			return Result::Ignored;
		if (modifierOf(key) && !downModifiers() && SwitchKey::record(status, held, SwitchKey::NO_KEY, false, false)) {
			stop();
			return Result::Saved;
		}
		return Result::Recording;
	}

private:
	int status = 0, held = 0;
	bool isRecording = false;
	std::set<int> swallowed;

	static int modifierOf(int key) {
		switch (key) {
		case 0xA0: case 0xA1: case 0x10: return SwitchKey::SHIFT;
		case 0xA2: case 0xA3: case 0x11: return SwitchKey::CTRL;
		case 0xA4: case 0xA5: case 0x12: return SwitchKey::ALT;
		case 0x5B: case 0x5C: return SwitchKey::WIN;
		}
		return 0;
	}

	int downModifiers() const {
		int modifiers = 0;
		for (int key : swallowed)
			modifiers |= modifierOf(key);
		return modifiers;
	}
};
