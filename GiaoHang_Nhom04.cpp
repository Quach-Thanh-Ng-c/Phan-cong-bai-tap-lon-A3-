int main() {
    QuanLyGiaoHang ql;
    try {
        int chon;
        do {
            cout << "\n===== QUAN LY GIAO HANG CHANG CUOI =====\n";
            cout << "1. Tao don hang moi\n";
            cout << "2. Chon cach tinh cuoc (" << ql.getBoTinhCuoc().getTen() << ")\n";
            cout << "3. Phan cong shipper\n";
            cout << "4. Cap nhat trang thai don hang\n";
            cout << "5. Tra cuu don hang\n";
            cout << "6. Thong ke thu nhap theo shipper\n";
            cout << "7. Thong ke don va doanh thu theo loai dich vu\n";
            cout << "0. Thoat\n";

            chon = DocSoNguyen("Chon chuc nang (0-7): ", 0, 7);
            switch (chon) {
                case 1: XuLyTaoDon(ql);           break;
                case 2: XuLyChonCachTinhCuoc(ql); break;
                case 3: XuLyPhanCong(ql);         break;
                case 4: XuLyCapNhatTrangThai(ql); break;
                case 5: XuLyTraCuu(ql);           break;
                case 6: ql.ThongKeTheoShipper();  break;
                case 7: ql.ThongKeTheoDichVu();   break;
                case 0:
                    if (!XuLyThoat(ql)) chon = -1;
                    break;
            }
        } while (chon != 0);
    } catch (const runtime_error &loi) {
        cout << "\n" << loi.what() << "\n";
        // Huy phan nhap do. Khong ghi de ket qua cu neu chua co don.
        if (ql.getSoDon() > 0 && !ql.LuuCSV()) {
            cout << "[LOI] Khong ghi duoc CSV.\n";
            return 1;
        }
    }
    return 0;
}
