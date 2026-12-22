# Nhóm 04 – Giao hàng chặng cuối



[Kho GitHub của nhóm](https://github.com/Quach-Thanh-Ng-c/Phan-cong-bai-tap-lon-A3-)



Mã nguồn C++17 cho bài tập lớn A3, học phần INF211. Nhóm thử bằng g++ 16.2.0 trên Windows.

## Mở dự án bằng Dev-C++ 5.11

Giải nén cả thư mục dự án. Trong Dev-C++ 5.11, chọn File → Open và mở GiaoHang_Nhom04.dev. Nếu khung soạn thảo trống, nháy đúp GiaoHang_Nhom04.cpp trong danh sách Project.

Nhấn F11 để biên dịch và chạy cả dự án. Makefile dùng g++ trong D:\w64devkit\bin nếu có. Trên máy khác, cần đặt g++ hỗ trợ C++17 trong PATH. Có thể nháy đúp Chay.bat để biên dịch và chạy ngoài Dev-C++.

## Biên dịch bằng g++ trên Windows

Mở Command Prompt tại thư mục mã nguồn. Nếu g++ trong PATH hỗ trợ C++17, có thể dùng hai lệnh sau để biên dịch cả sáu tệp .cpp và chạy chương trình.

~~~bat
g++ -std=c++17 -Wall -Wextra GiaoHang_Nhom04.cpp NhapLieu.cpp ^
  DonHang.cpp CachTinhCuoc.cpp Shipper.cpp QuanLyGiaoHang.cpp ^
  -o GiaoHang_Nhom04.exe
GiaoHang_Nhom04.exe
~~~

## Chạy thử hai đơn mẫu

Chọn 2 rồi 3 để tính theo thể tích. Tạo đơn nhanh D01 tại mục 1, chọn mục 3 để giao cho SP01. Chọn mục 4, nhập D01 và chọn trạng thái 3. Xem lại đơn bằng mục 5, lựa chọn 2.

Tạo tiếp đơn cồng kềnh D02, giao cho SP03 và xác nhận đã giao. Lần lượt chọn 6 và 7 để so sánh tổng thù lao với tổng doanh thu. Dữ liệu nhập theo thứ tự được ghi ở Phụ lục C.

## Lưu ý khi chạy

Chọn 0 để ghi donhang.csv và shipper.csv. Lần chạy sau bắt đầu với danh sách trống. Hãy sao lưu kết quả cũ trước khi chạy lại vì chương trình ghi lại hai tệp khi thoát.

## Kiểm tra kết quả

Chạy lệnh này trong Command Prompt sau khi biên dịch. Nên dùng một thư mục trống để tránh ghi đè hai tệp CSV của lần chạy trước.

~~~bat
GiaoHang_Nhom04.exe < DuLieuMau.txt
~~~

KT23 cho doanh thu 403.200 đồng và tổng thu nhập shipper 279.580 đồng. Khi hết dữ liệu, chương trình bỏ đơn đang nhập dở. Nếu có đơn đã nhập xong, chương trình ghi các đơn đó vào CSV rồi dừng.

Nếu có Python 3, chạy lệnh sau trong thư mục dự án để kiểm tra 26 ca trong báo cáo và 8 ca bổ sung. Tệp kiểm thử dùng thư mục tạm.

~~~bat
python kiem-thu\kiem_tra.py
~~~

Mã nguồn gồm sáu tệp .cpp và năm tệp .h. Mở tệp .dev để biên dịch chung. Bộ TDM-GCC 4.9.2 mặc định trong Dev-C++ 5.11 không hiểu -std=c++17. Có thể dùng [w64devkit](https://github.com/skeeto/w64devkit/releases) ở D:\w64devkit hoặc dùng một g++ mới trong PATH.
