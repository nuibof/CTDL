# CTDL — Cấu trúc dữ liệu và giải thuật (UTH 124002)

Khung dự án chuẩn **C++17** (Visual Studio 2026 x64 + Qt 6.11.2 MSVC), gồm 3 target chính trong Solution:
- **`Core`**: Phần lõi CTDL & giải thuật tự cài đặt (`include/core/`, `src/core/`), thuần C++17, tách biệt hoàn toàn khỏi giao diện.
- **`App`**: Ứng dụng chính Qt 6 GUI (`src/app/`), chỉ gọi API từ `Core` (hỗ trợ chuyển sang Console với `-Console`).
- **`Tests`**: Bộ kiểm thử cho `Core` (`tests/`).

## Cấu trúc thư mục

```text
CTDL/
├── CMakeLists.txt
├── CMakePresets.json
├── data/                # Dữ liệu mẫu (>= 30 bản ghi) & dữ liệu lớn (>= 10^4 bản ghi)
├── docs/
│   ├── report/          # Báo cáo (15-30 trang)
│   └── slides/          # Slide (10-15 trang)
├── include/core/        # Header phần lõi (ds, model, io, algo)
├── scripts/             # build.ps1, run.ps1, check_stl_rules.ps1
├── src/
│   ├── core/            # Cài đặt phần lõi (.cpp)
│   └── app/             # Giao diện Qt 6 + canvas/ trực quan hóa
└── tests/               # Kiểm thử phần lõi
```

## Mở & Build bằng Visual Studio 2026

1. Build tạo solution:
   ```powershell
   .\scripts\build.ps1 -Config Debug -RunTests
   ```
2. Mở file `build\vs\CTDL.slnx` bằng **Visual Studio 2026**, nhấn `F5` để chạy `App`.
3. Kiểm tra quy định không dùng STL container/hàm bị cấm trong `Core`:
   ```powershell
   .\scripts\check_stl_rules.ps1
   ```
