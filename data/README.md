# Dữ liệu danh bạ điện thoại

`sample_records.txt` có 30 liên hệ giả lập và 32 số điện thoại. Mỗi dòng TSV gồm họ tên, email, nhóm (`family`, `friends`, `work`) và từ một đến ba số. Tệp dùng UTF-8, không có dòng tiêu đề. Email có thể để trống. Mỗi số chỉ gồm chữ số và phải duy nhất trong toàn bộ danh bạ.

Mở `build/vs/CTDL.slnx`, chọn **App**, **Debug | x64** rồi nhấn **Ctrl+F5**. Dữ liệu mẫu làm lần chèn số thứ 29 đưa hệ số tải lên 29/41, vượt 0,7. Chương trình rehash từ 41 lên 83 ô. Sau khi nạp đủ 32 số, tải là 32/83. Nhập `0900000001` rồi `0910000001` để tìm cùng một liên hệ. Nhập `6780` để thử số không tồn tại hoặc để trống rồi Enter để thoát.

Nếu chưa có solution, từ thư mục gốc repo chạy:

```powershell
.\scripts\build.ps1 -Console -RunTests
```
