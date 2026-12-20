# A3 INF211 - Giao hàng chặng cuối

Nhóm 4 - Chủ đề 4 (Lập trình hướng đối tượng)

Chương trình C++ quản lý giao hàng chặng cuối: tạo 4 loại đơn, tính cước theo 3 cách, phân công shipper (xe máy, xe tải), cập nhật trạng thái, tra cứu, thống kê thu nhập/doanh thu và xuất file CSV khi thoát.

## Thành viên nhóm
* **Quách Thanh Ngọc (257140210086)** - Nhóm trưởng: quản lý kho, giao việc, duyệt PR, ghép `QuanLyGiaoHang`.
* **Trần Ngọc An (247480201003)**: thiết kế UML, lớp `DonHang`, 4 loại đơn, `DonHangFactory`, kiểm tra chuyển trạng thái.
* **Nguyễn Vũ Thủy Tiên (257480201121)**: 3 cách tính cước (Strategy), khối lượng quy đổi, điều kiện nhận đơn xe máy và xe tải.
* **Trần Minh Triết (257480201119)**: menu 7 chức năng, kiểm tra dữ liệu nhập, hiển thị chi tiết đơn và thống kê.
* **Trần Tấn Minh (257480201079)**: lập 24 ca kiểm thử (`KT01`–`KT24`), chạy thử báo lỗi qua Issues, chụp ảnh minh chứng, viết `README.md` và tổng hợp `AI_LOG.md`.

## Cách biên dịch và chạy
Mở file `GiaoHang_Nhom04.cpp` và bật chuẩn **C++17** khi biên dịch:

* **Dev-C++ 5.11:** vào `Tools -> Compiler Options`, tích chọn *Add the following commands when calling the compiler* và thêm `-std=c++17`, sau đó mở file `GiaoHang_Nhom04.cpp` và bấm **F11**.
* **g++:** chạy lệnh `g++ -std=c++17 GiaoHang_Nhom04.cpp -o main` rồi chạy `./main` (hoặc `main.exe` trên Windows).

## Cách chạy thử với dữ liệu mẫu
1. Mở file `DuLieuMau.txt` để xem thông số 4 đơn hàng chuẩn (`DH01`–`DH04`).
2. Chọn chức năng `1` trên menu và nhập lần lượt các thông số theo dữ liệu mẫu (nhập tiếng Việt không dấu để tránh lỗi font console).
3. Chạy tiếp các chức năng `2` (đổi cách tính cước), `3` (phân công shipper), `4` (cập nhật trạng thái), `5` (tra cứu), `6`–`7` (thống kê) và `0` (thoát, chương trình tự xuất `donhang.csv` và `shipper.csv`).

## Lưu ý làm việc
* Công việc và lỗi kiểm thử theo dõi trong tab **Issues**.
* Mỗi người làm trên nhánh riêng rồi mở **Pull Request** để nhóm trưởng duyệt và gộp vào `main`.
* Bảng 24 ca kiểm thử và ảnh minh chứng lưu trong thư mục kiểm thử của kho mã nguồn.
