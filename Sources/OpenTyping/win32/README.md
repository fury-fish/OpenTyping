# OpenTyping cho Windows
Bản Windows của [OpenTyping](../../../README.md), dùng chung lõi gõ và cùng bố cục cài đặt với bản macOS. Kiểu gõ, bảng mã và các tính năng chung xem ở [README chính](../../../README.md#tính-năng).

![Cửa sổ cài đặt trên Windows](../../../docs/images/windows-settings.png)

## Cài đặt
1. Tải file `OpenTyping…-Windows.zip` ở mục [Releases](https://github.com/fury-fish/OpenTyping/releases/latest) rồi giải nén vào nơi bất kỳ.
2. Chạy `OpenTyping64.exe` (máy 64-bit) hoặc `OpenTyping32.exe` (máy 32-bit). Giữ `OpenTypingUpdate.exe` cùng thư mục để cập nhật được.

File chưa được ký số nên Windows SmartScreen có thể cảnh báo ở lần chạy đầu.

## Sử dụng
Biểu tượng OpenTyping nằm ở khay hệ thống, cạnh đồng hồ:
- **Bấm một lần:** chuyển Việt/Anh.
- **Bấm đúp:** mở cửa sổ cài đặt.
- **Bấm chuột phải:** mở menu với kiểu gõ, bảng mã, bảng gõ tắt và công cụ chuyển mã.

Phím chuyển Việt/Anh mặc định là `Alt + Z`. Để đổi, mở mục *Bộ gõ*, bấm vào ô *Phím chuyển* rồi gõ tổ hợp phím mới.

## Tùy chọn riêng của Windows
- **Chạy với quyền Admin:** bật khi cần gõ trong game hoặc ứng dụng chạy quyền Admin. Mặc định tắt.
- **Sửa lỗi trên Chromium (beta):** cho Chrome, Edge, Brave. Cần bật *Sửa lỗi gợi ý*.
- **Gửi chữ qua Clipboard:** chỉ bật với ứng dụng bị lỗi khi gõ. Nội dung đang sao chép sẽ bị thay.
- **Hỗ trợ ứng dụng Metro.**
- **Tạo biểu tượng trên Desktop.**

## Build
Cần Visual Studio 2022 với bộ công cụ C++ (v143) và Windows SDK. Mở `OpenTyping/OpenTyping.sln`, chọn `Release` và `x64` hoặc `x86`, rồi build.

Test phần ghi phím chuyển không cần Windows, chỉ cần `clang++`:
```sh
sh Sources/OpenTyping/win32/tests/run.sh
```

## Giấy phép
Phát hành dưới giấy phép [GPL v3](../../../LICENSE). Bản gốc: [OpenKey](https://github.com/tuyenvm/OpenKey) © 2019 Mai Vũ Tuyên. Nếu phân phối lại bản sửa đổi, bạn phải công khai mã nguồn và ghi rõ bản gốc là OpenKey.
