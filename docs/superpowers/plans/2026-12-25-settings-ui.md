# Settings Window Redesign Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Replace the macOS settings and About windows with one SwiftUI sidebar window.

**Architecture:** Each control is an `@AppStorage` on the existing defaults key, so changes made from the menu show up by themselves; its setter also writes the matching engine global through a bridging header. `AppDelegate` keeps owning the window.

**Tech Stack:** SwiftUI (macOS 13+), Swift 5 mode, existing Objective-C++ app.

**Spec:** `docs/superpowers/specs/2026-12-25-settings-ui-design.md`

## Global Constraints
- Deployment target 13.0. No new dependency.
- Defaults keys and value encodings unchanged (0/1 integers; `DontCheckUpdate` is inverted).
- Every option takes effect immediately.
- UI text in Vietnamese.

## Review Focus
1. Modifier-only switch key (⌃⇧, saved as a negative integer): shown correctly, survives toggling beep → Task 1.
2. Recording the combination that is already active: must not toggle the language → Task 2.
3. Leaving the window while recording: old switch key still works → Task 2.
4. Turning spell check or the suggestion fix off: child options disabled, their saved values kept → Task 2.
5. Hiding the Dock icon from the settings window: window stays usable → Task 3.

---

### Task 1: Switch key encoding
**Files:** Create `ModernKey/SwitchKey.swift`; Test `tests/test_switch_key.swift`, `tests/run.sh` (all under `Sources/OpenTyping/macOS/`)

**Produces:** `struct SwitchKey { var status: Int32; var label: String; var beep: Bool; mutating func set(modifiers: NSEvent.ModifierFlags, key: UInt16?, character: UInt8?) ; static func isAllowed(...) -> Bool; static let none: Int32 }`

Bits: low byte key code (0xFE none), 0x100 ⌃, 0x200 ⌥, 0x400 ⌘, 0x800 ⇧, 0x8000 beep, top byte character.

- [ ] Tests: `0x7A000206` → "⌥ Z"; `-33519106` → "⌃ ⇧" with beep; `.none` → "Không dùng"; Space (code 49) → "⌥ Space"; recording keeps beep; ⇧+letter and a bare key are refused, ⇧+Space is allowed.
- [ ] Implement, `sh tests/run.sh` passes, commit.

### Task 2: Settings views
**Files:** Create `ModernKey/SettingsView.swift`, `ModernKey/SwitchKeyRecorder.swift`, `ModernKey/OpenTyping-Bridging-Header.h`

**Produces:** `@objc class SettingsWindow: NSObject { @objc static func makeWindowController() -> NSWindowController; @objc static func showAbout(Bool) }`

- [ ] Views for the six panes in the spec's table.
- [ ] Recorder: engine switch key is suspended while recording; Esc or losing the window restores it; Delete clears.
- [ ] Check in a separate test app (own defaults): press every switch, compare key and global with the old `ViewController.m`; screenshot each pane, light and dark.

### Task 3: Wire in, remove the old window
**Files:** Modify `AppDelegate.h/.m`, `OpenTyping.mm`, `main.m`, `Main.storyboard`, `vi-VN.lproj/Main.strings`, `project.pbxproj`, `README.md`; Delete `ViewController.h/.m`, `AboutViewController.h/.m`, `ExitButton*`, `ThumbUp*`

- [ ] Menu items, reopen and startup open the new window; "Giới thiệu" opens its pane.
- [ ] Release build has no new warnings; engine tests still pass.
- [ ] Install, open, check saved settings are unchanged and typing hook is active. Commit.
