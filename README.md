# OpenTyping
Bộ gõ tiếng Việt nguồn mở, miễn phí cho macOS và Windows.

OpenTyping là bản sửa đổi (từ tháng 12/2026) của [OpenKey](https://github.com/tuyenvm/OpenKey) do Mai Vũ Tuyên phát triển.

![Cửa sổ cài đặt trên macOS](docs/images/macos-settings.png)

- Dùng kỹ thuật `Backspace` nên không có gạch chân dưới chữ đang gõ.
- Tự nhận diện từ tiếng Anh khi đang gõ tiếng Việt.
- Cửa sổ cài đặt gọn, tự theo chế độ sáng/tối của máy.

| | Yêu cầu | Tài liệu |
|---|---|---|
| macOS | macOS 13 trở lên | [Cách build](macOS_Build.md) |
| Windows | Windows 10 hoặc 11 | [OpenTyping cho Windows](Sources/OpenTyping/win32/README.md) |

## Cài đặt
Tải bản mới nhất ở mục [Releases](https://github.com/fury-fish/OpenTyping/releases/latest).

**macOS**
1. Tải file `OpenTyping…-macOS.dmg`, mở ra rồi kéo `OpenTyping.app` vào thư mục `Applications`.
2. Mở ứng dụng. Bản này chưa được Apple xác nhận (notarize) nên macOS sẽ chặn lần đầu: vào *System Settings → Privacy & Security*, kéo xuống và bấm *Open Anyway*.
3. Vào *System Settings → Privacy & Security → Accessibility* và bật `OpenTyping`. Giữ quyền này bật khi đang dùng. Sau khi cập nhật bản mới, có thể phải tắt rồi bật lại quyền này.

**Windows**
- Tải file `OpenTyping…-Windows.zip` rồi xem [hướng dẫn cho Windows](Sources/OpenTyping/win32/README.md#cài-đặt).

**Lưu ý:** hãy tắt các bộ gõ khác (kể cả OpenKey) khi dùng OpenTyping. Hai bộ gõ chạy cùng lúc sẽ làm sai chữ.

## Kiểu gõ và bảng mã
- **Kiểu gõ:** Telex, VNI, Simple Telex 1, Simple Telex 2.
- **Bảng mã:** Unicode dựng sẵn, TCVN3 (ABC), VNI Windows, Unicode tổ hợp, Vietnamese Locale CP 1258.

## Tính năng
Các mục dưới đây xếp theo đúng thứ tự trong cửa sổ cài đặt.

**Bộ gõ**
- **Phím chuyển Việt/Anh:** bấm vào ô rồi gõ tổ hợp phím bạn muốn. Có thể kêu beep khi chuyển.
- **Tự nhận diện tiếng Anh/Việt:** giữ nguyên từ tiếng Anh khi gõ Telex (`test` không thành `tét`). Chạm ⌥ (macOS) hoặc Ctrl phải (Windows) để đổi lại từ vừa gõ, OpenTyping sẽ nhớ cho lần sau.
- **Nhớ chế độ gõ theo ứng dụng:** mỗi ứng dụng tự trở về tiếng Việt hoặc tiếng Anh như lần dùng trước.

**Chính tả**
- **Kiểm tra chính tả:** hạn chế bỏ dấu sai trên từ không phải tiếng Việt, và tự khôi phục phím với từ sai.
- Cho phép z, w, j, f làm phụ âm đầu.
- Tạm tắt kiểm tra chính tả bằng phím Ctrl, cho các từ như Đắk Lắk, Krông.
- Đặt dấu oà, uý thay vì òa, úy.
- Viết hoa chữ cái đầu câu.

**Gõ tắt**
- **Bảng gõ tắt:** tự đặt từ gõ tắt, dùng được cả khi gõ tiếng Anh, tự viết hoa theo từ gõ tắt.
- **Gõ nhanh phụ âm đôi:** cc→ch, gg→gi, kk→kh, nn→ng, qq→qu, pp→ph, tt→th.
- **Gõ nhanh phụ âm đầu:** f→ph, j→gi, w→qu.
- **Gõ nhanh phụ âm cuối:** g→ng, h→nh, k→ch.

**Hệ thống**
- Khởi động cùng máy, kiểm tra bản mới khi khởi động, biểu tượng đơn sắc.

**Nâng cao**
- Sửa lỗi gợi ý trên thanh địa chỉ trình duyệt và Excel.
- **Nhớ bảng mã theo ứng dụng:** hợp với Photoshop, CAD… khi còn dùng VNI hoặc TCVN3.
- Tắt tiếng Việt khi bàn phím hệ thống khác tiếng Anh.
- Tạm tắt OpenTyping bằng phím ⌘ (macOS) hoặc Alt (Windows) cho tới khi gõ từ mới.

**Công cụ chuyển mã** (mở từ menu): chuyển văn bản cũ viết bằng VNI, TCVN3… sang Unicode và ngược lại, có thể đặt phím tắt để chuyển nhanh nội dung trong Clipboard.

## Phát triển
- `main` là nhánh chính để build và chạy. `master` giữ nguyên theo OpenKey gốc để lấy cập nhật.
- `Sources/OpenTyping/engine` là lõi gõ dùng chung, `macOS` và `win32` là phần riêng của từng hệ điều hành. [Bản Linux](Sources/OpenTyping/linux/README.md) chưa có.

Chạy test (trên macOS, cần Xcode):
```sh
sh Sources/OpenTyping/engine/tests/run.sh
sh Sources/OpenTyping/macOS/tests/run.sh
sh Sources/OpenTyping/win32/tests/run.sh
```

[Lịch sử thay đổi của OpenKey](CHANGELOG.md)

## Giấy phép
OpenTyping phát hành dưới giấy phép [GPL v3](LICENSE). Bạn có thể tải mã nguồn về build và sửa theo ý mình. Nếu phân phối lại bản sửa đổi, bạn phải công khai mã nguồn và ghi rõ bản gốc là OpenKey.

## Ghi công
- Bản gốc: [OpenKey](https://github.com/tuyenvm/OpenKey) © 2019 Mai Vũ Tuyên. Bạn có thể [ủng hộ tác giả OpenKey](https://tuyenvm.github.io/donate.html).
- Dữ liệu tần suất từ Anh/Việt: [FrequencyWords](https://github.com/hermitdave/FrequencyWords) của Hermit Dave, giấy phép CC-BY-SA 4.0.
