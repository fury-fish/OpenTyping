import AppKit

@main struct TestSwitchKey {
    static func main() {
        func label(_ status: Int32) -> String { SwitchKey(status: status).label }
        precondition(label(0x7A000206) == "⌥ Z")
        precondition(label(-33519106) == "⌃ ⇧") // modifiers only, saved as a negative number
        precondition(SwitchKey(status: -33519106).beep)
        precondition(label(SwitchKey.none) == "Không dùng")

        var key = SwitchKey(status: -33519106)
        precondition(key.record(modifiers: .option, key: 6, character: "z"))
        precondition(key.status == Int32(bitPattern: 0x7A008206)) // beep kept
        key.beep = false
        precondition(key.status == 0x7A000206)
        precondition(key.record(modifiers: [.control, .shift]))
        precondition(key.status == Int32(bitPattern: 0xFE0009FE))
        precondition(key.record(modifiers: .shift, key: 49, character: " ") && key.label == "⇧ Space")

        let before = key.status
        precondition(!key.record(modifiers: .shift, key: 0, character: "A"))
        precondition(!key.record(modifiers: [], key: 6, character: "z"))
        precondition(!key.record(modifiers: .option, key: 122, character: "\u{F704}")) // F1 has no character to show
        precondition(key.status == before)

        key.beep = true
        key.clear()
        precondition(key.label == "Không dùng" && key.beep)
        print("switch key: ALL PASSED")
    }
}
