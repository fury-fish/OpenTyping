import ServiceManagement
import SwiftUI

enum SettingsPane: String, CaseIterable, Identifiable {
    case typing = "Bộ gõ", spelling = "Chính tả", shortcuts = "Gõ tắt"
    case system = "Hệ thống", advanced = "Nâng cao", about = "Giới thiệu"

    var id: Self { self }

    var icon: String {
        switch self {
        case .typing: return "keyboard"
        case .spelling: return "text.badge.checkmark"
        case .shortcuts: return "bolt"
        case .system: return "gearshape"
        case .advanced: return "wrench.and.screwdriver"
        case .about: return "info.circle"
        }
    }
}

final class SettingsNavigation: ObservableObject {
    @Published var pane: SettingsPane? = .typing
}

@objc final class SettingsWindow: NSObject {
    private static let navigation = SettingsNavigation()

    @objc static func makeWindowController() -> NSWindowController {
        let window = NSWindow()
        window.styleMask = [.titled, .closable, .miniaturizable, .resizable, .fullSizeContentView]
        window.isReleasedWhenClosed = false
        window.title = "OpenTyping"
        window.contentViewController = NSHostingController(rootView: SettingsView(navigation: navigation)) // sets the pane as title
        window.setContentSize(NSSize(width: 700, height: 540))
        window.center()
        return NSWindowController(window: window)
    }

    @objc static func showAbout() {
        navigation.pane = .about
    }
}

struct SettingsView: View {
    @ObservedObject var navigation: SettingsNavigation

    var body: some View {
        NavigationSplitView {
            List(SettingsPane.allCases, selection: $navigation.pane) { pane in
                Label(pane.rawValue, systemImage: pane.icon)
            }
            .navigationSplitViewColumnWidth(180)
            .withoutSidebarToggle()
        } detail: {
            Form {
                switch navigation.pane ?? .typing {
                case .typing: TypingPane()
                case .spelling: SpellingPane()
                case .shortcuts: ShortcutsPane()
                case .system: SystemPane()
                case .advanced: AdvancedPane()
                case .about: AboutPane()
                }
            }
            .formStyle(.grouped)
            .navigationTitle((navigation.pane ?? .typing).rawValue)
        }
        .frame(minWidth: 620, minHeight: 420)
    }
}

private extension View {
    @ViewBuilder func withoutSidebarToggle() -> some View {
        if #available(macOS 14.0, *) {
            toolbar(removing: .sidebarToggle)
        } else {
            self
        }
    }
}

/// An on/off option: saves under `key` and hands the new value to the engine right away.
private struct Option: View {
    private let title: String
    private let help: String?
    private let apply: (Int32) -> Void
    @AppStorage private var isOn: Bool
    @Environment(\.isEnabled) private var isEnabled

    init(_ title: String, key: String, help: String? = nil, apply: @escaping (Int32) -> Void = { _ in }) {
        self.title = title
        self.help = help
        self.apply = apply
        _isOn = AppStorage(wrappedValue: false, key)
    }

    var body: some View {
        Toggle(isOn: Binding(get: { isOn }, set: { isOn = $0; apply($0 ? 1 : 0) })) {
            Text(title).foregroundStyle(isEnabled ? .primary : .tertiary)
            if let help { Text(help) }
        }
    }
}

private struct TypingPane: View {
    @AppStorage("InputMethod") private var inputMethod = 0
    @AppStorage("InputType") private var inputType = 0
    @AppStorage("CodeTable") private var codeTable = 0

    var body: some View {
        Section {
            Picker("Chế độ gõ", selection: Binding(get: { inputMethod }, set: { if $0 != inputMethod { appDelegate.onInputMethodSelected() } })) {
                Text("Tiếng Việt").tag(1)
                Text("English").tag(0)
            }
            .pickerStyle(.segmented)
            Picker("Kiểu gõ", selection: Binding(get: { inputType }, set: { appDelegate.onInputTypeSelectedIndex(Int32($0)) })) {
                ForEach(Array(["Telex", "VNI", "Simple Telex 1", "Simple Telex 2"].enumerated()), id: \.offset) { Text($1) }
            }
            Picker("Bảng mã", selection: Binding(get: { codeTable }, set: { appDelegate.onCodeTableChanged(Int32($0)) })) {
                ForEach(Array((OpenTypingManager.getTableCodes() as? [String] ?? []).enumerated()), id: \.offset) { Text($1) }
            }
        }
        Section("Chuyển Việt / Anh") {
            SwitchKeyRows()
            Option("Tự nhận diện tiếng Anh/Việt", key: "vAutoDetectLanguage",
                   help: "Giữ nguyên từ tiếng Anh khi gõ Telex. Chạm ⌥ để đổi lại từ vừa gõ.") { vAutoDetectLanguage = $0 }
            Option("Nhớ chế độ gõ theo ứng dụng", key: "UseSmartSwitchKey") { vUseSmartSwitchKey = $0 }
        }
    }
}

private struct SpellingPane: View {
    @AppStorage("Spelling") private var isChecking = false

    var body: some View {
        Section {
            Option("Kiểm tra chính tả", key: "Spelling", help: "Hạn chế bỏ dấu sai trên từ không phải tiếng Việt") {
                vCheckSpelling = $0
                OnSpellCheckingChanged()
            }
            Group {
                Option("Tự khôi phục phím với từ sai", key: "RestoreIfInvalidWord") { vRestoreIfWrongSpelling = $0 }
                Option("Cho phép z, w, j, f làm phụ âm đầu", key: "vAllowConsonantZFWJ") { vAllowConsonantZFWJ = $0 }
                Option("Tạm tắt bằng phím ⌃", key: "vTempOffSpelling", help: "Cho các từ như Đắk Lắk, Krông") { vTempOffSpelling = $0 }
            }
            .disabled(!isChecking)
        }
        Section("Cách viết") {
            Option("Đặt dấu oà, uý", key: "ModernOrthography", help: "Thay vì òa, úy") { vUseModernOrthography = $0 }
            Option("Viết hoa chữ cái đầu câu", key: "UpperCaseFirstChar") { vUpperCaseFirstChar = $0 }
        }
    }
}

private struct ShortcutsPane: View {
    @AppStorage("UseMacro") private var isUsingMacro = false

    var body: some View {
        Section("Từ gõ tắt của bạn") {
            Option("Cho phép gõ tắt", key: "UseMacro") { vUseMacro = $0 }
            Group {
                Option("Dùng cả khi gõ tiếng Anh", key: "UseMacroInEnglishMode") { vUseMacroInEnglishMode = $0 }
                Option("Tự viết hoa theo từ gõ tắt", key: "vAutoCapsMacro") { vAutoCapsMacro = $0 }
            }
            .disabled(!isUsingMacro)
            LabeledContent("Bảng gõ tắt") {
                Button("Mở bảng…") { appDelegate.onMacroSelected() }
            }
        }
        Section("Gõ nhanh phụ âm") {
            Option("Phụ âm đôi", key: "QuickTelex", help: "cc→ch, gg→gi, kk→kh, nn→ng, qq→qu, pp→ph, tt→th") { vQuickTelex = $0 }
            Option("Phụ âm đầu", key: "vQuickStartConsonant", help: "f→ph, j→gi, w→qu") { vQuickStartConsonant = $0 }
            Option("Phụ âm cuối", key: "vQuickEndConsonant", help: "g→ng, h→nh, k→ch") { vQuickEndConsonant = $0 }
        }
    }
}

private struct SystemPane: View {
    @AppStorage("DontCheckUpdate") private var isSkippingUpdateCheck = false

    var body: some View {
        Section("Khởi động") {
            Option("Khởi động cùng macOS", key: "RunOnStartup") {
                appDelegate.setRunOnStartup($0 == 1)
                // turned off in System Settings before: only the user can allow it again
                if $0 == 1, SMAppService.mainApp.status == .requiresApproval {
                    SMAppService.openSystemSettingsLoginItems()
                }
            }
            Option("Mở cửa sổ này khi khởi động", key: "ShowUIOnStartup")
            Toggle("Kiểm tra bản mới khi khởi động", isOn: Binding(get: { !isSkippingUpdateCheck }, set: { isSkippingUpdateCheck = !$0 }))
        }
        Section("Hiển thị") {
            Option("Biểu tượng đơn sắc trên thanh menu", key: "GrayIcon") { appDelegate.setGrayIcon($0 == 1) }
            Option("Hiện biểu tượng trên Dock", key: "vShowIconOnDock") {
                vShowIconOnDock = $0
                appDelegate.showIcon(onDock: $0 == 1)
                DispatchQueue.main.async { appDelegate.onControlPanelSelected() } // leaving the Dock hides the window
            }
        }
    }
}

private struct AdvancedPane: View {
    @AppStorage("FixRecommendBrowser") private var isFixingSuggestions = false
    @State private var isConfirmingReset = false

    var body: some View {
        Section("Sửa lỗi tương thích") {
            Option("Sửa lỗi gợi ý", key: "FixRecommendBrowser", help: "Trên thanh địa chỉ trình duyệt, Excel") { vFixRecommendBrowser = $0 }
            Option("Sửa lỗi trên Chromium (beta)", key: "vFixChromiumBrowser") { vFixChromiumBrowser = $0 }
                .disabled(!isFixingSuggestions)
            Option("Gửi từng phím", key: "SendKeyStepByStep", help: "Chỉ bật với ứng dụng bị lỗi khi gõ") { vSendKeyStepByStep = $0 }
            Option("Hỗ trợ bàn phím Dvorak, Colemak", key: "vPerformLayoutCompat") { vPerformLayoutCompat = $0 }
        }
        Section("Khác") {
            Option("Nhớ bảng mã theo ứng dụng", key: "vRememberCode") { vRememberCode = $0 }
            Option("Tắt tiếng Việt khi bộ gõ hệ thống khác tiếng Anh", key: "vOtherLanguage") { vOtherLanguage = $0 }
            Option("Tạm tắt OpenTyping bằng phím ⌘", key: "vTempOffOpenTyping", help: "Cho tới khi bạn gõ từ mới") { vTempOffOpenTyping = $0 }
        }
        Section {
            LabeledContent("Khôi phục mặc định") {
                Button("Khôi phục…") { isConfirmingReset = true }
            }
        }
        .alert("Bạn có chắc chắn muốn thiết lập lại cấu hình mặc định?", isPresented: $isConfirmingReset) {
            Button("Khôi phục", role: .destructive) {
                appDelegate.loadDefaultConfig()
                UserDefaults.standard.set(0, forKey: "ShowUIOnStartup")
            }
            Button("Không", role: .cancel) {}
        }
    }
}

private struct AboutPane: View {
    @State private var isCheckingUpdate = false

    private var version: String {
        let info = Bundle.main.infoDictionary ?? [:]
        return "Phiên bản \(info["CFBundleShortVersionString"] ?? "") (build \(info["CFBundleVersion"] ?? "")), \(OpenTypingManager.getBuildDate() ?? "")"
    }

    var body: some View {
        Section {
            VStack(spacing: 6) {
                Image(nsImage: NSApp.applicationIconImage)
                    .resizable()
                    .frame(width: 88, height: 88)
                    .accessibilityHidden(true)
                Text("OpenTyping").font(.title2.bold())
                Text("Bộ gõ tiếng Việt nguồn mở, miễn phí")
                Text(version).foregroundStyle(.secondary).textSelection(.enabled)
            }
            .frame(maxWidth: .infinity)
            .padding(.vertical, 8)
        }
        Section {
            LabeledContent("Phiên bản mới") {
                Button(isCheckingUpdate ? "Đang kiểm tra…" : "Kiểm tra…") {
                    isCheckingUpdate = true
                    OpenTypingManager.checkNewVersion(NSApp.keyWindow) { isCheckingUpdate = false }
                }
                .disabled(isCheckingUpdate)
            }
            LabeledContent("Mã nguồn") {
                Link("GitHub", destination: URL(string: "https://github.com/fury-fish/OpenTyping")!)
            }
        } footer: {
            Link("© 2019 Mai Vũ Tuyên · GPL v3", destination: URL(string: "https://github.com/fury-fish/OpenTyping/blob/main/LICENSE")!)
                .buttonStyle(.plain)
                .font(.footnote)
                .foregroundStyle(.secondary)
                .frame(maxWidth: .infinity)
        }
    }
}
