# A3 INF211 - Giao hàng chặng cuối

Nhóm 4 - Chủ đề 4 (Lập trình hướng đối tượng)

Chương trình C++ quản lý giao hàng chặng cuối: tạo 4 loại đơn, tính cước theo 3 cách, phân công shipper (xe máy, xe tải), cập nhật trạng thái, tra cứu và thống kê thu nhập.

Thành viên nhóm
- Quách Thanh Ngọc (257140210086) - Nhóm trưởng: quản lý kho, giao việc, duyệt PR, ghép QuanLyGiaoHang.
- Trần Ngọc An (247480201003): thiết kế UML, lớp DonHang, 4 loại đơn, DonHangFactory, kiểm tra chuyển trạng thái.
- Nguyễn Vũ Thủy Tiên (257480201121): 3 cách tính cước (Strategy), khối lượng quy đổi, điều kiện nhận đơn xe máy và xe tải.
- Trần Minh Triết (257480201119): menu 6 chức năng, kiểm tra dữ liệu nhập, hiển thị chi tiết đơn và thống kê.
- Trần Tấn Minh (257480201079): lập 22 ca kiểm thử, chạy thử báo lỗi qua Issues, chụp ảnh chạy, viết README và tổng hợp AI_LOG.md.

Cách biên dịch và chạy
Cần bật chuẩn C++17 khi biên dịch:
- Dev-C++: vào Tools -> Compiler Options, thêm '-std=c++17', sau đó mở file '.cpp' chính và bấm F11.
- g++: chạy lệnh 'g++ -std=c++17' *.cpp -o main` rồi chạy './main' (hoặc 'main.exe' trên Windows).

Lưu ý làm việc
- Công việc và lỗi kiểm thử theo dõi trong tab Issues.
- Mỗi người làm trên nhánh riêng rồi mở Pull Request để nhóm trưởng duyệt và gộp vào main.
- Nhật ký sử dụng AI ghi trong file 'AI_LOG.md'.
