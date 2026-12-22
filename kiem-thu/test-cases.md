# Kiểm thử bài giao hàng chặng cuối

g++ 16.2.0, C++17 trên Windows. Mỗi ca chạy trong thư mục riêng. Giá và thu nhập tính bằng đồng.

## 26 ca trong Chương 4

| Mã | Chức năng | Dữ liệu vào | Kết quả mong đợi | Kết quả thực tế | Đạt |
|---|---|---|---|---|---|
| KT01 | Menu | Nhập “abc” | Yêu cầu nhập số | Báo sai kiểu | ✓ |
| KT02 | Menu | Chọn 8 | Yêu cầu số 0-7 | Báo lỗi | ✓ |
| KT03 | Menu | Ba dấu cách | Yêu cầu nhập lại | Báo trống | ✓ |
| KT04 | Thoát | Chọn 0 | Ghi 2 tệp CSV rồi dừng | Đủ 2 tệp | ✓ |
| KT05 | Nhập cân | 0 rồi 2 kg | Bỏ 0, nhận 2 kg | Nhận 2 kg | ✓ |
| KT06 | Cân nặng | 0,01 kg, đơn thường | Tính 1 kg, thu 8.000 | 8.000 | ✓ |
| KT07 | Khoảng cách | Đơn thường, 7 km | 12.000 + 35.000 | 47.000 | ✓ |
| KT08 | Thể tích | Đơn thường, quy đổi 4 kg | 4 × 8.000 | 32.000 | ✓ |
| KT09 | Đơn nhanh | D01, tính theo thể tích | 53.200 và 9,8 giờ | 53.200 và 9,8 giờ | ✓ |
| KT10 | Hỏa tốc | Cùng kiện với D01 | 53.200 × 1,35 + 25.000 | 96.820 | ✓ |
| KT11 | Cồng kềnh | D02, 25 kg, 70 × 40 × 30 cm | Tính 25 kg, thu 350.000 | 350.000 | ✓ |
| KT12 | Trùng mã | Tạo D01 hai lần | Từ chối lần 2 | Báo trùng | ✓ |
| KT13 | Xe máy | 20 kg, dài 60 cm | SP01 nhận đơn | Đã nhận | ✓ |
| KT14 | Xe máy | 20,01 kg | SP01 từ chối | Từ chối | ✓ |
| KT15 | Xe máy | 2 kg, cạnh 61 cm | SP01 từ chối | Từ chối | ✓ |
| KT16 | Xe máy | Cồng kềnh, 1 kg | SP01 từ chối | Từ chối | ✓ |
| KT17 | Xe tải | Cồng kềnh, 500 kg | SP03 nhận đơn | Đã nhận | ✓ |
| KT18 | Xe tải | 500,01 kg | Cảnh báo, SP03 từ chối | Cảnh báo và từ chối | ✓ |
| KT19 | Trạng thái | Chưa có xe, chọn đang giao | Yêu cầu phân công | Báo thiếu shipper | ✓ |
| KT20 | Đảo trạng thái | Đã giao về mới | Giữ đã giao | DaGiao | ✓ |
| KT21 | Hủy đơn | Hủy D01 rồi lọc đơn hủy | Hiện D01 | Có D01 | ✓ |
| KT22 | Giữ giá | Đổi cách tính sau phân công | Giữ 53.200 | 53.200 | ✓ |
| KT23 | Thống kê | D01, D02 đã giao, chọn 6 rồi 7 | Thù lao 279.580, doanh thu 403.200 | 279.580 và 403.200 | ✓ |
| KT24 | Hết dữ liệu | Đóng luồng nhập (EOF) | Dừng đọc khi hết dữ liệu | Thoát, không lặp | ✓ |
| KT25 | Sức chứa | Thêm đơn thứ 101 | Giữ 100 đơn | Báo đầy | ✓ |
| KT26 | Giao lặp | Xác nhận D01 hai lần | Chỉ cộng một lần | 34.580 | ✓ |

KT24 thử hết dữ liệu tại menu, khi đang nhập đơn đầu tiên và khi đang nhập đơn thứ hai. Lần cuối chỉ xuất đơn D01 đã nhập đủ.

## Tám ca bổ sung ngoài báo cáo

- KT27 — Phân công SP02 cho D01 đang do SP01 giao. Giữ SP01 và cước đã chốt. Đạt.
- KT28 — Hủy đơn đang giao rồi xác nhận giao xong. Từ chối và giữ thu nhập cũ. Đạt.
- KT29 — Nhập 2kg, dòng trống, số âm rồi 2. Chỉ chấp nhận giá trị cuối. Đạt.
- KT30 — Xác nhận đã giao khi đơn còn mới. Giữ trạng thái Moi. Đạt.
- KT31 — Nhập địa chỉ có dấu nháy kép và chấm phẩy. Đọc CSV được đúng địa chỉ và đủ 15 cột. Đạt.
- KT32 — Phân công đơn đã hủy. Giữ trạng thái Huy và để trống mã shipper. Đạt.
- KT33 — Tra mã đơn và mã shipper không có. Báo lỗi và quay lại menu. Đạt.
- KT34 — Đổi sang tính theo cân nặng trước khi phân công D01. Cước mới bằng 31.600 đồng. Đạt.
