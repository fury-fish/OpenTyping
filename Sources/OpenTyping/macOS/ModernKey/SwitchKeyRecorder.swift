import AppKit
import Carbon.HIToolbox
import SwiftUI

/// The switch shortcut and its beep: click the button, then press the new shortcut.
struct SwitchKeyRows: View {
    @AppStorage("SwitchKeyStatus") private var saved = 0
    @StateObject private var recorder = SwitchKeyRecorder()

    private var current: SwitchKey {
        SwitchKey(status: saved == 0 ? vSwitchKeyStatus : Int32(truncatingIfNeeded: saved)) // 0: never changed
    }

    var body: some View {
        LabeledContent {
            Button(recorder.prompt ?? current.label) {
                recorder.isRecording ? recorder.stop() : recorder.start(from: current, save: save)
            }
            .accessibilityLabel("Phím chuyển: \(recorder.prompt ?? current.label)")
        } label: {
            Text("Phím chuyển")
            Text(recorder.isRecording ? "Esc để hủy, Delete để bỏ phím chuyển" : "Bấm vào rồi gõ tổ hợp phím mới")
        }
        .onReceive(NotificationCenter.default.publisher(for: NSWindow.didResignKeyNotification)) { _ in recorder.stop() }
        .onDisappear { recorder.stop() }

        Toggle(isOn: Binding(get: { current.beep }, set: { isOn in
            recorder.stop()
            var key = current
            key.beep = isOn
            save(key)
        })) {
            Text("Kêu beep khi chuyển")
        }
    }

    private func save(_ key: SwitchKey) {
        vSwitchKeyStatus = key.status
        saved = Int(key.status)
    }
}

private final class SwitchKeyRecorder: ObservableObject {
    @Published private(set) var prompt: String?
    var isRecording: Bool { monitor != nil }

    private var monitor: Any?
    private var key = SwitchKey(status: SwitchKey.none)
    private var save: (SwitchKey) -> Void = { _ in }
    private var down: NSEvent.ModifierFlags = []
    private var held: NSEvent.ModifierFlags = []

    func start(from key: SwitchKey, save: @escaping (SwitchKey) -> Void) {
        self.key = key
        self.save = save
        down = []
        held = []
        prompt = "Gõ phím…"
        vSwitchKeyStatus = SwitchKey.none // or the event tap swallows the current shortcut and switches language
        monitor = NSEvent.addLocalMonitorForEvents(matching: [.keyDown, .flagsChanged]) { [weak self] event in
            self?.handle(event)
            return nil
        }
    }

    func stop() {
        guard let monitor else { return }
        NSEvent.removeMonitor(monitor)
        self.monitor = nil
        prompt = nil
        vSwitchKeyStatus = key.status
    }

    private func finish() {
        stop()
        save(key)
    }

    private func handle(_ event: NSEvent) {
        let modifiers = event.modifierFlags.intersection([.control, .option, .shift, .command])
        if event.type == .flagsChanged {
            if !modifiers.subtracting(down).isEmpty {
                held.formUnion(modifiers)
            }
            down = modifiers
            if modifiers.isEmpty, key.record(modifiers: held) {
                finish()
            } else if !held.isEmpty {
                prompt = SwitchKey.symbols(held)
            }
            return
        }

        held = []
        switch (Int(event.keyCode), modifiers.isEmpty) {
        case (kVK_Escape, true):
            stop()
        case (kVK_Delete, true), (kVK_ForwardDelete, true):
            key.clear()
            finish()
        default:
            if key.record(modifiers: modifiers, key: event.keyCode, character: event.characters(byApplyingModifiers: [])) {
                finish()
            } else {
                NSSound.beep()
                prompt = "Gõ phím…"
            }
        }
    }
}
