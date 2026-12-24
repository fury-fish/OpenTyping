import AppKit
import Carbon.HIToolbox

/// The language switch shortcut, packed the way Engine.h and OpenTyping.mm read it.
struct SwitchKey {
    static let none = Int32(bitPattern: 0xFE0000FE) // EMPTY_HOTKEY in OpenTyping.mm
    private static let noKey: UInt32 = 0xFE
    private static let beepBit: UInt32 = 0x8000
    private static let modifierBits: [(flag: NSEvent.ModifierFlags, bit: UInt32, symbol: String)] = [
        (.control, 0x100, "⌃"), (.option, 0x200, "⌥"), (.shift, 0x800, "⇧"), (.command, 0x400, "⌘"),
    ]

    var status: Int32

    private var bits: UInt32 { UInt32(bitPattern: status) }

    var beep: Bool {
        get { bits & Self.beepBit != 0 }
        set { status = Int32(bitPattern: newValue ? bits | Self.beepBit : bits & ~Self.beepBit) }
    }

    var label: String {
        var parts = Self.modifierBits.filter { bits & $0.bit != 0 }.map(\.symbol)
        let key = bits & 0xFF
        if key == UInt32(kVK_Space) {
            parts.append("Space")
        } else if key != Self.noKey {
            parts.append(String(UnicodeScalar(UInt8(bits >> 24))).uppercased())
        }
        return parts.isEmpty ? "Không dùng" : parts.joined(separator: " ")
    }

    static func symbols(_ modifiers: NSEvent.ModifierFlags) -> String {
        modifierBits.filter { modifiers.contains($0.flag) }.map(\.symbol).joined(separator: " ")
    }

    /// Records a new shortcut; a nil key means modifiers only. Returns false when it would get in the way of typing.
    mutating func record(modifiers: NSEvent.ModifierFlags, key: UInt16? = nil, character: String? = nil) -> Bool {
        let held = Self.modifierBits.filter { modifiers.contains($0.flag) }
        guard !held.isEmpty else { return false }
        var new = held.reduce(bits & Self.beepBit) { $0 | $1.bit }
        if let key {
            if key == UInt16(kVK_Space) {
                new |= UInt32(kVK_Space) << 24 | UInt32(kVK_Space)
            } else {
                guard modifiers.intersection([.control, .option, .command]) != [],
                      let ascii = character?.utf8.first, (0x21...0x7E).contains(ascii) else { return false }
                new |= UInt32(ascii) << 24 | UInt32(key)
            }
        } else {
            new |= Self.noKey << 24 | Self.noKey
        }
        status = Int32(bitPattern: new)
        return true
    }

    mutating func clear() {
        status = Int32(bitPattern: UInt32(bitPattern: Self.none) | bits & Self.beepBit)
    }
}
