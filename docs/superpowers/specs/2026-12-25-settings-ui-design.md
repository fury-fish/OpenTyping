# Settings window redesign (macOS)

Approved 2026-12-25.

**Why:** the settings window packs 27 on/off options into two-column tabs, with explanations only in tooltips. Opening it should show what you came to change right away.

**Goals:** sidebar layout like System Settings, light/dark automatically, explanations visible under each option, every existing option and saved value kept.

**Non-goals:** Windows (next, same grouping), new options, the macro table and code-convert windows (stay separate, unchanged), menu bar menu.

**Must not happen:** a saved setting is lost or changes meaning; an option stops taking effect immediately.

## Approaches
1. **SwiftUI grouped form (picked):** the look comes from the system, least code. Needs macOS 13 (was 12).
2. AppKit, hand-built: keeps macOS 12, much more drawing code.
3. Restyle the storyboard: fastest, still cluttered.

## Layout
| Pane | Contents |
|---|---|
| Bộ gõ | Chế độ gõ (Việt/English), Kiểu gõ, Bảng mã · Phím chuyển, beep, tự nhận diện Anh/Việt, nhớ chế độ theo ứng dụng |
| Chính tả | Kiểm tra chính tả → tự khôi phục, z w j f, tạm tắt ⌃ · oà/uý, viết hoa đầu câu |
| Gõ tắt | Cho phép gõ tắt → cả khi tiếng Anh, tự viết hoa, mở bảng · phụ âm đôi, đầu, cuối |
| Hệ thống | Khởi động cùng macOS, mở cửa sổ khi khởi động, kiểm tra bản mới · biểu tượng đơn sắc, Dock |
| Nâng cao | Sửa lỗi gợi ý → Chromium, gửi từng phím, layout khác · nhớ bảng mã, tắt khi bộ gõ khác, tạm tắt ⌘ · khôi phục mặc định |
| Giới thiệu | Phiên bản, kiểm tra bản mới, mã nguồn, tác giả gốc |

"→" marks options disabled while their parent is off.

- Switch key: click, then press the new combination. Modifier-only combinations stay possible.
- "OK" and "Kết thúc" are gone: changes apply immediately, quitting is in the menu.
- The menu's "Giới thiệu" opens the Giới thiệu pane; the separate About window is removed.

## Left to the builder
File layout, how SwiftUI reaches the engine's globals, icons, window size.
