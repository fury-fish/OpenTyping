# Tự nhận diện tiếng Anh / tiếng Việt - Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Khi đang bật tiếng Việt kiểu Telex, OpenTyping tự nhận ra từ tiếng Anh và giữ nguyên (`test` không thành `tét`), còn từ tiếng Việt vẫn bỏ dấu như cũ.

**Architecture:** Engine vẫn bỏ dấu ngay khi gõ. Khi hết từ (Space hoặc dấu câu), bộ nhận diện so phím thô với một bảng điểm Anh/Việt nhúng sẵn, cộng điểm ngữ cảnh từ các từ trước, rồi giữ bản tiếng Việt hoặc trả lại phím thô qua cơ chế `vRestore` sẵn có. Người dùng chạm ⌥ để đổi lại từ vừa gõ, và lựa chọn đó được ghi nhớ.

**Tech Stack:** C++14 (engine dùng chung macOS/Windows), Objective-C++, Win32, Python 3 (chỉ để sinh dữ liệu). Không thêm thư viện.

**Spec:** mục "Thiết kế" ngay dưới đây.

## Thiết kế

### Số liệu nền (đo trên engine hiện tại, 24/12/2026)
Dữ liệu: [FrequencyWords 2018](https://github.com/hermitdave/FrequencyWords) (phụ đề phim, 50.000 từ mỗi ngôn ngữ), tính theo tần suất, bật "Kiểm tra chính tả" và "Cho phép z w j f".

| Trường hợp | Từ Anh bị sai | Từ Việt bị sai |
|---|---|---|
| Hiện tại, tắt "Tự khôi phục phím với từ sai" | 30,5% | 0% |
| Hiện tại, bật "Tự khôi phục phím với từ sai" | 14,4% | 0% |
| Mới, chưa có ngữ cảnh (cộng 0) | 1,33% | 0,16% |
| Mới, đang viết tiếng Việt (cộng -40) | 2,46% | 0,02% |
| Mới, đang viết tiếng Anh (cộng +22) | 0,27% | 0,91% |

Đây là mô phỏng trên từng từ, không phải kết quả gõ thật. Văn phong phụ đề khác email và code, nên Task 4 kiểm tra lại bằng câu đầy đủ.

### Cách quyết định
- Bảng chỉ chứa từ Anh mà Telex làm biến dạng: 1.560 từ trong 20.000 từ phổ biến nhất (bản đầu của plan dùng 10.000; mở rộng để có `reset`, `buffer`...).
- `score = round(10 * ln(P_anh(phím thô) / P_việt(chữ sau bỏ dấu)))`, kẹp trong [-127, 127]. Ví dụ: `for` 112, `this` 47, `test` 48, `too` 38, `been` 9, `did` -13, `car` -19, `sex` -42.
- Giữ tiếng Anh khi `score + ngữ cảnh > 0`.
- Ngữ cảnh lấy từ từ rõ ngôn ngữ gần nhất. Từ có dấu là Việt; từ được giữ tiếng Anh hoặc sai chính tả tiếng Việt là Anh; từ không dấu hợp lệ (`toi`, `can`) không đổi ngữ cảnh.
- Lựa chọn người dùng đã dạy bằng ⌥ luôn thắng bảng điểm.

### Không làm trong bản này
- Đổi chữ ngay giữa từ: `te` chưa đủ để biết là `test` hay `tét`, chữ sẽ nhảy qua lại.
- Mô hình AI hoặc gửi phím lên mạng. Mọi thứ chạy trên máy.
- VNI: dấu gõ bằng số nên gần như không đụng từ tiếng Anh.

## Global Constraints

- Engine dùng chung: không gọi API macOS/Windows trong `Sources/OpenTyping/engine`.
- macOS tối thiểu 12.0; C++14; không thêm dependency.
- Tên cài đặt: `vAutoDetectLanguage`, mặc định `0` (tắt). Khi tắt, hành vi gõ giống hệt hiện tại.
- Chỉ chạy khi `vLanguage == 1` và `vInputType != vVNI`.
- Nhãn giao diện: `Tự nhận diện tiếng Anh/Việt`.
- Không ghi nội dung người dùng gõ ra log hay đĩa; chỉ lưu các từ người dùng chủ động đổi bằng ⌥.
- Dữ liệu FrequencyWords là CC-BY-SA 4.0 (tương thích một chiều với GPLv3): ghi nguồn trong file sinh ra và README.

## Review Focus

- **Xóa lùi giữa từ rồi gõ tiếp:** `KeyStates` không còn khớp chữ trên màn hình (gõ `moiws`, xóa 1, gõ `s` rồi Space hiện ra `moiw`). Không được tự đổi từ đã bị xóa lùi. → Task 4
- **Chữ hoa:** `Test`, `TEST` phải trả lại đúng chữ hoa đã gõ. → Task 4
- **Dấu câu và gõ tắt:** `test,` vẫn được nhận diện; từ là phím gõ tắt thì gõ tắt thắng. → Task 4
- **Câu Việt chen từ Anh:** `tô phở`, `bên này`, `cả nhà` không bị thành `too`, `been`, `car`. → Task 4
- **Chạm ⌥ sau khi đã click chuột hoặc đổi app:** không được xóa nhầm chữ ở chỗ khác. → Task 6

---

### Task 1: Khung test cho engine và sửa lỗi `were`

Gõ `were` hiện gửi ra ký tự rỗng U+0000 rồi `ể`. Cần sửa trước vì các test sau dựa vào kết quả engine.

**Files:**
- Create: `Sources/OpenTyping/engine/tests/EngineHarness.h`, `Sources/OpenTyping/engine/tests/test_engine.cpp`, `Sources/OpenTyping/engine/tests/run.sh`
- Modify: `Sources/OpenTyping/engine/Engine.cpp`

**Interfaces:**
- Produces: `std::string typeKeys(const std::string& keys)`: bắt đầu phiên mới, gõ từng phím (chữ hoa là kèm Shift, `<` là Backspace, có hỗ trợ Space `,` `.`), trả về chữ hiện trên màn hình dạng UTF-8. Biến cài đặt của engine được định nghĩa trong harness với Telex, chính tả bật, khôi phục từ sai bật.
- Produces: `run.sh` biên dịch `engine/*.cpp` cùng mọi `tests/test_*.cpp` bằng `clang++ -std=gnu++14 -fsanitize=address,undefined`, chạy, và thoát khác 0 nếu có test sai.

- [ ] **Step 1: Viết test**

```cpp
CHECK_EQ(typeKeys("moiws "), "mới ");
CHECK_EQ(typeKeys("nguwowif "), "người ");
CHECK_EQ(typeKeys("tieengs vieetj "), "tiếng việt ");
CHECK_EQ(typeKeys("were").find('\0'), std::string::npos);
CHECK_EQ(typeKeys("were"), "ưể");
```

- [ ] **Step 2: Chạy** `sh Sources/OpenTyping/engine/tests/run.sh`. Kỳ vọng: chỉ hai dòng `were` FAIL.
- [ ] **Step 3: Tìm vì sao `hData` chứa giá trị mà cả `getCharacterCode` lẫn `keyCodeToCharacter` không đổi được** (nghi ngờ `ư` tạo từ phím `w` đứng riêng, mang `STANDALONE_MASK`), rồi sửa tại nơi tạo giá trị đó.
- [ ] **Step 4: Chạy lại.** Kỳ vọng: tất cả PASS.
- [ ] **Step 5: Commit** `fix: stop sending an empty character for words like "were"`

### Task 2: Sinh bảng điểm

**Files:**
- Create: `tools/gen_language_data.py`, `Sources/OpenTyping/engine/tests/dump_words.cpp`, `Sources/OpenTyping/engine/LanguageData.h`, `Sources/OpenTyping/engine/LanguageData.cpp` (file sinh ra)
- Modify: `README.md` (dòng ghi nguồn dữ liệu)
- Test: `Sources/OpenTyping/engine/tests/test_language_data.cpp`

**Interfaces:**
- Consumes: `typeKeys` (Task 1).
- Produces:

```cpp
struct LanguageScore { const char* word; signed char score; };
extern const LanguageScore kLanguageScores[];   // sắp xếp theo strcmp
extern const int kLanguageScoreCount;
```

- [ ] **Step 1: Viết test:** bảng sắp xếp tăng dần, không trùng, chỉ gồm `[a-z]`; số dòng từ 700 đến 1100; `for`, `this`, `test` có điểm > 40; `did`, `car`, `sex` có điểm < 0; `hello`, `user` không có trong bảng.
- [ ] **Step 2: Chạy `run.sh`.** Kỳ vọng: lỗi biên dịch vì chưa có `LanguageData.h`.
- [ ] **Step 3: Viết `dump_words.cpp`**: đọc mỗi dòng một từ từ stdin, in `từ<TAB>kết quả engine khi hết từ`.
- [ ] **Step 4: Viết `gen_language_data.py <en_50k.txt> <vi_50k.txt>`**: lấy 10.000 từ `[a-z]+` phổ biến nhất, chạy qua `dump_words`, giữ từ có kết quả khác phím thô, tính `score` theo công thức ở "Thiết kế" với `P_việt` tối thiểu `1e-7`. Script nhận file có sẵn, không tự tải; URL nguồn ghi ở đầu script.
- [ ] **Step 5: Sinh file và chạy lại `run.sh`.** Kỳ vọng: PASS.
- [ ] **Step 6: Commit** `feat: add English/Vietnamese word score table`

### Task 3: Bộ nhận diện

**Files:**
- Create: `Sources/OpenTyping/engine/LanguageDetector.h`, `Sources/OpenTyping/engine/LanguageDetector.cpp`
- Test: `Sources/OpenTyping/engine/tests/test_language_detector.cpp`

**Interfaces:**
- Consumes: `kLanguageScores`, `kLanguageScoreCount` (Task 2).
- Produces:

```cpp
enum class WordLanguage { Unknown, Vietnamese, English };
void ldResetContext();
void ldObserve(WordLanguage language);                 // Unknown: không đổi ngữ cảnh
bool ldShouldKeepEnglish(const std::string& rawWord);  // rawWord chữ thường
void ldSetOverride(const std::string& rawWord, WordLanguage language);
void ldLoadOverrides(const Byte* data, int size);      // dữ liệu hỏng: bỏ qua, không crash
void ldSaveOverrides(std::vector<Byte>& outData);
```

Hằng số: `VIETNAMESE_CONTEXT = -40`, `NEUTRAL_CONTEXT = -12` (bản đầu của plan là 0; `bên`, `hải` ở đầu câu bị đổi thành `been`, `hair`), `ENGLISH_CONTEXT = 22`.

- [ ] **Step 1: Viết test**

```cpp
ldResetContext();
CHECK(ldShouldKeepEnglish("test"));   CHECK(!ldShouldKeepEnglish("car"));
CHECK(!ldShouldKeepEnglish("moiws")); // không có trong bảng
ldObserve(WordLanguage::Vietnamese);
CHECK(!ldShouldKeepEnglish("too"));   CHECK(ldShouldKeepEnglish("for"));
ldObserve(WordLanguage::Unknown);     CHECK(!ldShouldKeepEnglish("too"));
ldObserve(WordLanguage::English);
CHECK(ldShouldKeepEnglish("car"));    CHECK(!ldShouldKeepEnglish("sex"));
ldSetOverride("car", WordLanguage::Vietnamese);
CHECK(!ldShouldKeepEnglish("car"));
```

Thêm: lưu rồi nạp lại cho cùng kết quả; `ldLoadOverrides` với dữ liệu bị cắt ở từng độ dài không đọc quá bộ nhớ (ASan bắt lỗi).

- [ ] **Step 2: Chạy `run.sh`.** Kỳ vọng: lỗi biên dịch.
- [ ] **Step 3: Cài đặt** bằng tìm nhị phân trên bảng và một `std::map<std::string, WordLanguage>` cho phần người dùng dạy.
- [ ] **Step 4: Chạy lại.** Kỳ vọng: PASS.
- [ ] **Step 5: Commit** `feat: add language detector`

### Task 4: Nối vào engine

**Files:**
- Modify: `Sources/OpenTyping/engine/Engine.h`, `Sources/OpenTyping/engine/Engine.cpp` (hai nhánh hết từ trong `vKeyHandleEvent`: dấu câu và `KEY_SPACE`)
- Test: `Sources/OpenTyping/engine/tests/test_auto_language.cpp`

**Interfaces:**
- Consumes: các hàm `ld*` (Task 3).
- Produces: `extern int vAutoDetectLanguage;`

- [ ] **Step 1: Viết test** với `vAutoDetectLanguage = 1` (mỗi dòng là một phiên có ngữ cảnh mới)

```cpp
CHECK_EQ(typeKeys("test "), "test ");      CHECK_EQ(typeKeys("Test, "), "Test, ");
CHECK_EQ(typeKeys("TEST "), "TEST ");      CHECK_EQ(typeKeys("sorry "), "sorry ");
CHECK_EQ(typeKeys("this is for us "), "this is for us ");
CHECK_EQ(typeKeys("toi ddang hocj "), "toi đang học ");
CHECK_EQ(typeKeys("minhf thichs too phowr "), "mình thích tô phở ");
CHECK_EQ(typeKeys("nhaf been nayf "), "nhà bên này ");
CHECK_EQ(typeKeys("guwir file test cho anh "), "gửi file test cho anh ");
```

Thêm:
  - `typeKeys("moiws<s ")` cho cùng kết quả khi `vAutoDetectLanguage` là 0 và 1 (từ đã xóa lùi thì không tự đổi).
  - Khi `test` là phím gõ tắt, kết quả là nội dung gõ tắt.
  - Khi `vAutoDetectLanguage = 0`, 882 từ trong bảng cho kết quả y như trước khi có tính năng.
  - Khi `vInputType = vVNI`, bật hay tắt cho cùng kết quả.

- [ ] **Step 2: Chạy `run.sh`.** Kỳ vọng: các dòng tiếng Anh FAIL.
- [ ] **Step 3: Cài đặt `static bool keepEnglishWord(const int& handleCode)`** gọi sau bước gõ tắt và trước `checkRestoreIfWrongSpelling`. Lấy phím thô từ `KeyStates[0.._stateIndex)`; nếu `ldShouldKeepEnglish` thì trả lại phím thô theo đúng cách `checkRestoreIfWrongSpelling` đang làm. Không dùng lại điều kiện "có nguyên âm mang dấu" của hàm đó, vì nó bỏ sót `did` → `đi`, `sorry` → `sory`. Thêm cờ `_wordEdited`, bật khi Backspace trong từ, tắt ở `startNewSession`. Gọi `ldObserve` sau mỗi từ, và `ldResetContext` khi có sự kiện chuột.
- [ ] **Step 4: Khi `vAutoDetectLanguage = 1`, coi `vRestoreIfWrongSpelling` là bật** tại hai nhánh hết từ, không sửa giá trị cài đặt của người dùng.
- [ ] **Step 5: Thêm test độ chính xác** với `tests/fixtures/vi.txt` và `tests/fixtures/en.txt`, mỗi file 100 câu tự viết (chat, email công việc, kỹ thuật); câu Việt được đổi sang phím Telex với dấu ở cuối từ. Kỳ vọng: từ Việt đúng ≥ 99,5%, từ Anh đúng ≥ 97%. Không đạt thì chỉnh ba hằng số ngữ cảnh, không sửa câu mẫu.
- [ ] **Step 6: Chạy lại.** Kỳ vọng: PASS.
- [ ] **Step 7: Commit** `feat: keep English words while typing Telex`

### Task 5: Bật/tắt trên macOS

**Files:**
- Modify: `ModernKey/AppDelegate.m`, `ModernKey/OpenTyping.mm`, `ModernKey/ViewController.h`, `ModernKey/ViewController.m`, `ModernKey/Base.lproj/Main.storyboard`, `OpenTyping.xcodeproj/project.pbxproj` (thêm `LanguageData.cpp`, `LanguageDetector.cpp`), tất cả trong `Sources/OpenTyping/macOS/`

**Interfaces:**
- Consumes: `vAutoDetectLanguage`, `ldResetContext`, `ldLoadOverrides`.
- Produces: khóa UserDefaults `vAutoDetectLanguage` (int), `autoLanguageOverrides` (data).

- [ ] **Step 1: Thêm biến và khóa** theo đúng mẫu của `vTempOffOpenTyping` (khai báo, `loadDefaultConfig`, `LOAD_DATA`, `fillData`, `IBAction onAutoDetectLanguage:`).
- [ ] **Step 2: Thêm checkbox vào tab "Bộ gõ"** làm hàng thứ 7, giảm khoảng cách các hàng từ 35pt xuống 30pt. Tooltip: `Giữ nguyên từ tiếng Anh khi đang gõ tiếng Việt kiểu Telex. Chạm phím ⌥ để đổi lại từ vừa gõ.`
- [ ] **Step 3: Gọi `ldResetContext()` trong `OnActiveAppChanged`.**
- [ ] **Step 4: Kiểm tra:** `xcodebuild` thành công; chụp cửa sổ ở cả giao diện sáng và tối, không có ô nào đè nhau hoặc bị cắt chữ; bật ô, mở lại app, ô vẫn bật.
- [ ] **Step 5: Commit** `feat: add auto language detection setting on macOS`

### Task 6: Chạm ⌥ để đổi lại từ vừa gõ

**Files:**
- Modify: `Sources/OpenTyping/engine/Engine.h`, `Sources/OpenTyping/engine/Engine.cpp`, `Sources/OpenTyping/macOS/ModernKey/OpenTyping.mm`
- Test: `Sources/OpenTyping/engine/tests/test_flip_word.cpp`

**Interfaces:**
- Consumes: `ldSetOverride`, `ldSaveOverrides`, `ldObserve`.
- Produces: `bool vFlipLastWord();` trả về `true` và điền `HookState` (`vWillProcess`, số lần xóa, ký tự mới kể cả Space/dấu câu) nếu đổi được. Harness thêm phím `~` để gọi hàm này.

- [ ] **Step 1: Viết test**

```cpp
CHECK_EQ(typeKeys("test ~"), "tét ");
CHECK_EQ(typeKeys("test ~~"), "test ");
CHECK_EQ(typeKeys("hair, ~"), "hair, ");   // đã có Space sau dấu phẩy: không đổi
CHECK_EQ(typeKeys("car.~"), "car.");       // mặc định là "cả."
CHECK_EQ(typeKeys("test ~test "), "tét tét ");  // đã học
CHECK_EQ(typeKeys("test a~"), "test a");   // đã gõ tiếp: không đổi
```

Thêm: sau sự kiện chuột, `vFlipLastWord()` trả về `false`; sau khi đổi, Backspace rồi gõ tiếp vẫn sửa đúng từ đang hiện.

- [ ] **Step 2: Chạy `run.sh`.** Kỳ vọng: FAIL.
- [ ] **Step 3: Cài đặt trong engine:** nhớ phím thô, bản đã bỏ dấu và phím kết thúc của từ gần nhất; hủy khi có bất kỳ phím, chuột hay phiên mới nào khác; không nhớ khi phím kết thúc là Return, Tab hoặc mũi tên. Khi đổi, cập nhật cả phần tử cuối của `_typingStates`.
- [ ] **Step 4: Nối trên macOS:** tách đoạn gửi kết quả trong nhánh `kCGEventKeyDown` của `OpenTypingCallback` thành `SendHookResult()`. Trong nhánh `kCGEventFlagsChanged`, khi nhả ⌥ mà không có phím khác xen giữa (theo mẫu `vTempOffOpenTyping`), gọi `vFlipLastWord()`, gửi kết quả, rồi lưu `autoLanguageOverrides`. Phím chuyển ngôn ngữ của người dùng luôn được xét trước.
- [ ] **Step 5: Chạy `run.sh` và gõ thử** trong TextEdit, Chrome, Terminal, Spotlight: `test`, Space, chạm ⌥. Kỳ vọng `tét`.
- [ ] **Step 6: Commit** `feat: tap Option to flip and learn the last word`

### Task 7: Windows

**Files:**
- Modify trong `Sources/OpenTyping/win32/OpenTyping/OpenTyping/`: `OpenTyping.vcxproj`, `OpenTyping.vcxproj.filters`, `AppDelegate.cpp`, `OpenTyping.cpp`, `stdafx.h`, `MainControlDialog.h`, `MainControlDialog.cpp`, `OpenTyping.rc`, `resource.h`

**Interfaces:**
- Consumes: `vAutoDetectLanguage`, `vFlipLastWord`, các hàm `ld*`.

- [ ] **Step 1: Thêm 4 file engine mới vào project**, thêm cài đặt và checkbox theo mẫu `vTempOffOpenTyping`.
- [ ] **Step 2: Gán chạm Ctrl phải cho `vFlipLastWord()`.** Không dùng Alt vì chạm Alt mở thanh menu của Windows.
- [ ] **Step 3: Đẩy nhánh lên và chờ GitHub Actions "MSBuild".** Kỳ vọng: x86 và x64 đều build thành công.
- [ ] **Step 4: Gõ thử trên máy Windows thật** trong Notepad và Chrome với bộ câu ở Task 4. CI không kiểm tra được bước này.
- [ ] **Step 5: Commit** `feat: add auto language detection on Windows`
