#undef NDEBUG
#include <cassert>
#include <cstdio>
#include "../OpenTyping/OpenTyping/SwitchKey.h"

using Result = SwitchKeyRecorder::Result;
enum { LSHIFT = 0xA0, LCTRL = 0xA2, LALT = 0xA4, LWIN = 0x5B, Z = 'Z', F1 = 0x70 };

int main() {
	assert(SwitchKey::label(SwitchKey::DEFAULT_STATUS, L"Z") == L"Alt + Z");
	assert(SwitchKey::label((int)0xFE0089FE, L"") == L"Ctrl + Shift");
	assert(SwitchKey::label((int)0xFE0000FE, L"") == L"Không dùng");

	SwitchKeyRecorder recorder;

	//modifiers only: saved when the last one goes up, beep kept
	recorder.start(SwitchKey::DEFAULT_STATUS | SwitchKey::BEEP);
	assert(recorder.keyDown(LCTRL, false) == Result::Recording);
	assert(recorder.keyDown(LSHIFT, false) == Result::Recording);
	assert(recorder.keyUp(LCTRL) == Result::Recording);
	assert(recorder.keyUp(LSHIFT) == Result::Saved);
	assert(recorder.savedStatus() == (int)0xFE0089FE);
	assert(!recorder.isBusy());

	//a key: saved right away, but the keys stay swallowed until they are up
	recorder.start(recorder.savedStatus());
	recorder.keyDown(LALT, false);
	assert(recorder.keyDown(Z, true) == Result::Saved);
	assert(recorder.savedStatus() == (SwitchKey::DEFAULT_STATUS | SwitchKey::BEEP));
	assert(recorder.isBusy() && recorder.keyDown('A', true) == Result::Ignored);
	recorder.keyUp(Z);
	recorder.keyUp(LALT);
	assert(!recorder.isBusy());

	//refused: would get in the way of typing; letting go of Shift afterwards must not save it
	const int before = recorder.savedStatus();
	recorder.start(before);
	assert(recorder.keyDown(Z, true) == Result::Refused);
	recorder.keyUp(Z);
	recorder.keyDown(LSHIFT, false);
	assert(recorder.keyDown(Z, true) == Result::Refused);
	recorder.keyUp(Z);
	assert(recorder.keyUp(LSHIFT) == Result::Recording);
	recorder.keyDown(LALT, false);
	assert(recorder.keyDown(F1, false) == Result::Refused);
	recorder.keyUp(F1);
	recorder.keyUp(LALT);
	assert(recorder.keyDown(0x1B, false) == Result::Cancelled);
	recorder.keyUp(0x1B);
	assert(recorder.savedStatus() == before);

	//Shift + Space is fine, Win is one of the modifiers
	recorder.start(before);
	recorder.keyDown(LSHIFT, false);
	recorder.keyDown(LWIN, false);
	assert(recorder.keyDown(0x20, true) == Result::Saved);
	assert(SwitchKey::label(recorder.savedStatus(), L"Space") == L"Shift + Win + Space");
	recorder.keyUp(0x20);
	recorder.keyUp(LWIN);
	recorder.keyUp(LSHIFT);

	//Delete clears the shortcut and keeps the beep
	recorder.start(before);
	assert(recorder.keyDown(0x08, false) == Result::Saved);
	assert(recorder.savedStatus() == (int)0xFE0080FE);

	puts("switch key: ALL PASSED");
}
