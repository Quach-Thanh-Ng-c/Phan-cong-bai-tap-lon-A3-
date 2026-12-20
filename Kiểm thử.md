# Bảng ca kiểm thử (KT01 - KT24)

Nhóm 4 - Chủ đề 4: Quản lý giao hàng chặng cuối  
Ghi chú: Cột "Kết quả thực tế" và "Đánh giá" để trống để điền sau khi chạy thử chương trình (Commit 16).

| Mã | Chức năng | Đầu vào | Kết quả mong đợi | Kết quả thực tế | Đánh giá |
| :--- | :--- | :--- | :--- | :--- | :--- |
| KT01 | Tạo đơn thường | Mục 1 -> Loại 1, mã `DH01`, 2.5kg, 20x15x10cm, 5km (theo `DuLieuMau.txt`, cước mặc định thể tích) | Tạo thành công `DH01`, cước tạm tính `20000 VND`, dự kiến `26.5 gio` |Đạt | |
| KT02 | Tạo đơn nhanh | Mục 1 -> Loại 2, mã `DH02`, 5kg, 30x20x15cm, 10km | Tạo thành công `DH02`, cước tạm tính `64000 VND`, dự kiến `10.5 gio` | Đạt | |
| KT03 | Tạo đơn hỏa tốc | Mục 1 -> Loại 3, mã `DH03`, 1.5kg, 15x10x10cm, 8km | Tạo thành công `DH03`, cước tạm tính `60370 VND`, dự kiến `2.1 gio` | Đạt | |
| KT04 | Tạo đơn cồng kềnh | Mục 1 -> Loại 4, mã `DH04`, 35kg, 80x60x50cm, 15km | Tạo thành công `DH04`, quy đổi 48kg > 35kg, cước `626000 VND`, dự kiến `24.0 gio` | Đạt | |
| KT05 | Tạo đơn trùng mã | Mục 1 -> Loại 1, nhập lại mã `DH01` đã có | Báo `[LOI NGHIEP VU]` mã đơn đã tồn tại, không thêm vào danh sách | Đạt | |
| KT06 | Tính cước theo cân nặng | Mục 2 -> Chọn 1 (Theo cân nặng), xem lại cước `DH01` (2.5kg) | Đổi sang `Theo Can Nang`, cước `DH01` là `20000 VND` | Đạt | |
| KT07 | Tính cước cân nặng < 1kg | Đang ở cách tính cân nặng, tạo đơn thường `DH05` nặng `0.4kg`, 10x10x10cm, 3km | Tính tối thiểu 1kg, cước tạm tính `8000 VND` | Đạt | |
| KT08 | Tính cước theo khoảng cách | Mục 2 -> Chọn 2 (Theo khoảng cách), xem cước `DH01` (5km) | Đổi sang `Theo Khoang Cach`, cước `DH01` là `12000 + 5*5000 = 37000 VND` | Đạt | |
| KT09 | Tính cước theo thể tích | Mục 2 -> Chọn 3 (Theo thể tích), tạo đơn thường `DH06` nặng `2kg`, 50x40x30cm, 5km | Khối lượng quy đổi `12kg > 2kg`, cước tạm tính `96000 VND` | Đạt | |
| KT10 | Phân công xe máy hợp lệ | Mục 2 chọn lại thể tích -> Mục 3 -> `DH01` cho `SP01` (Xe máy) | Phân công thành công, `DH01` chuyển `DangGiao`, chốt cước `20000 VND` | Đạt | |
| KT11 | Xe máy nhận đơn cồng kềnh | Mục 3 -> Phân công `DH04` (Đơn cồng kềnh) cho `SP01` (Xe máy) | Báo `[LOI NGHIEP VU]` shipper xe máy không thể nhận đơn `DH04` | Đạt | |
| KT12 | Xe tải nhận đơn cồng kềnh | Mục 3 -> Phân công `DH04` cho `SP03` (Xe tải) | Phân công thành công, `DH04` chuyển `DangGiao`, chốt cước `626000 VND` | Đạt | |
| KT13 | Xe tải nhận đơn nhỏ | Mục 3 -> Phân công `DH02` (5kg, 30x20x15cm) cho `SP03` (Xe tải) | Báo `[LOI NGHIEP VU]` xe tải không nhận đơn nhỏ dưới ngưỡng | Đạt | |
| KT14 | Phân công sai mã / sai trạng thái | Mục 3 -> Phân công lại `DH01` (đang `DangGiao`) cho `SP02` | Báo `[LOI NGHIEP VU]` chỉ phân công đơn đang ở trạng thái `Moi` | Đạt | |
| KT15 | Cập nhật DangGiao -> DaGiao | Mục 4 -> `DH01`, chọn 3 (`DaGiao`) | Cập nhật thành công, cộng thù lao `+13000 VND` (65% của 20000) cho `SP01` | Đạt | |
| KT16 | Cập nhật Moi -> Huy | Mục 4 -> `DH03` (đang `Moi`), chọn 4 (`Huy`) | Cập nhật thành công `DH03 -> Huy` |Đạt | |
| KT17 | Chuyển trạng thái sai | Mục 4 -> `DH01` (đã `DaGiao`), chọn 4 (`Huy`) | Báo `[LOI NGHIEP VU]` chuyển trạng thái không hợp lệ | Đạt | |
| KT18 | Chuyển DangGiao khi chưa có shipper | Mục 4 -> `DH02` (chưa phân công), chọn 2 (`DangGiao`) | Báo `[LOI NGHIEP VU]` đơn chưa phân công shipper | Đạt | |
| KT19 | Nhập liệu chuỗi rỗng | Mục 1 -> Ở bước nhập mã đơn hoặc tên người gửi bấm Enter bỏ trống | Báo `[LOI]` không được để trống và yêu cầu nhập lại | Đạt | |
| KT20 | Nhập sai lựa chọn menu | Ở menu chính nhập chữ `abc` hoặc số `9` | Báo `[LOI]` nhập số nguyên hợp lệ trong `[0, 7]` và cho nhập lại | Đạt | |
| KT21 | Nhập khối lượng không hợp lệ | Mục 1 -> Ở bước nhập khối lượng nhập `-5` hoặc `0` | Báo `[LOI]` nhập số thực hợp lệ trong `[0.01, 10000]` và cho nhập lại | Đạt | |
| KT22 | Tra cứu đơn theo mã & trạng thái | Mục 5 -> Chọn 2 nhập `DH01`; sau đó chọn 3 lọc trạng thái `DaGiao` | Hiển thị đúng chi tiết `DH01` và danh sách lọc chỉ có đơn `DaGiao` | Đạt | |
| KT23 | Thống kê shipper & dịch vụ | Chạy Mục 6 và Mục 7 sau khi `DH01` đã giao | Mục 6 hiện `SP01` có 1 đơn, thu nhập `13000 VND`; Mục 7 hiện doanh thu đơn thường `20000 VND` | Đạt | |
| KT24 | Thoát và xuất file CSV | Ở menu chính chọn `0` | Chương trình báo đã lưu dữ liệu CSV và thoát; sinh ra 2 file `donhang.csv` và `shipper.csv` | Đạt | |
