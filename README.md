# Count-Min Sketch for Wikipedia titles (C++)

Implements a simple Count-Min Sketch (CMS) to approximate unigram counts from the English Wikipedia titles dump. The program reads the decompressed titles file using a 5-character buffer, tokenizes titles with regex, and lets you query comma-separated words like `water,river`.

## Chuẩn bị dữ liệu
- Tải file `enwiki-...-all-titles-...` và GIẢI NÉN nếu là `.gz` (7‑Zip/WinRAR).
- Đặt file giải nén vào thư mục `data/`, ví dụ: `D:\DSA\data\enwiki-latest-all-titles-in-ns0`.

## Cách build trên Windows (PowerShell)
Bạn đã có `g++` (MSYS2/MinGW). Build nhanh:
```powershell
cd D:\DSA
g++ -std=c++17 -O2 src\main.cpp src\cms.cpp src\text_processor.cpp -o cms.exe
```
Tùy chọn (nếu dùng MSVC): mở “x64 Native Tools Command Prompt for VS” rồi:
```bat
cd D:\DSA
cl /std:c++17 /O2 /EHsc src\main.cpp src\cms.cpp src\text_processor.cpp /Fe:cms.exe
```

## Cách chạy
Giả sử file ở `D:\DSA\data\enwiki-latest-all-titles-in-ns0`:
```powershell
cd D:\DSA
.\n```
`cms.exe "./data/enwiki-latest-all-titles-in-ns0" 80 5`

- Tham số thứ 2: `width` (≤ 100). Thứ 3: `depth` (số hàm băm). Ví dụ nhanh hơn một chút: `60 4`.
- Trong khi đang nạp file bạn có thể nhấn phím bất kỳ để dừng sớm.

## Tương tác truy vấn
Khi thấy dòng `Enter comma-separated words (or empty to exit):`, gõ các từ cách nhau bằng dấu phẩy rồi Enter:
```
water,river
```
Chương trình in `count` (ước lượng) và `%` trên tổng số token đã đọc.

### Chạy nhanh không tương tác (pipe)
```powershell
"water,river" | .\cms.exe ".\data\enwiki-latest-all-titles-in-ns0" 80 5
@"
water,river
apple
"@ | .\cms.exe ".\data\enwiki-latest-all-titles-in-ns0" 80 5
```

## Khắc phục sự cố
- `Cannot open file`: kiểm tra đường dẫn chính xác và có dấu ngoặc kép nếu có khoảng trắng:
  ```powershell
  Test-Path ".\data\enwiki-latest-all-titles-in-ns0"
  Get-ChildItem .\data | Select-Object -First 5
  ```
- Gõ truy vấn ở sai nơi: chỉ gõ khi thấy prompt của chương trình. Nếu thấy `>>` của PowerShell, nhấn `Esc`, chạy lại `cms.exe` rồi nhập.
- Muốn dừng nạp sớm: nhấn phím bất kỳ trong lúc đang hiện dòng “Reading file with 5-char buffer…”.

## Yêu cầu đã đáp ứng
- CMS tự cài đặt, `width ≤ 100`, `depth` tuỳ chọn; hash modulo `width` (<100).
- Regex dùng để lọc tiêu đề (bắt đầu bằng ký tự không chữ/số hoặc có `/`) và tách token theo ký tự không chữ‑số.
- Đọc file bằng buffer 5 ký tự; chế độ truy vấn nhập danh sách từ cách nhau bằng dấu phẩy.

## Ghi chú
- CMS có thể overestimate do va chạm băm; tăng `width/depth` để tăng độ chính xác (đổi lại chậm hơn và tốn RAM hơn).
