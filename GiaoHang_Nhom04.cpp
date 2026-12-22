// BTL INF211 - Nhom 04 - Chu de 04: He thong Quan ly Giao hang Chang cuoi
#include "QuanLyGiaoHang.h"
#include "NhapLieu.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <utility>

using namespace std;

void XuLyTaoDon(QuanLyGiaoHang &ql) {
    cout << "\n--- TAO DON HANG MOI ---\n";
    int loai = DocSoNguyen("Chon loai don (1:Thuong, 2:Nhanh, 3:HoaToc, 4:CongKenh): ", 1, 4);
    string ma = DocChuoi("Ma don hang: ");
    if (ql.TimDonTheoMa(ma)) {
        cout << "[LOI NGHIEP VU] Ma don '" << ma << "' da ton tai!\n";
        return;
    }
    unique_ptr<DonHang> d = DonHangFactory::TaoDonHang(loai);
    if (!d) {
        cout << "[LOI] Loai don khong hop le!\n";
        return;
    }
    d->Nhap(ma);
    string tenLoai = d->getLoaiDichVu();
    double cuoc = d->tinhCuoc(ql.getBoTinhCuoc());
    double tg = d->thoiGianDuKien();
    if (d->getKhoiLuongKg() > 500) {
        cout << "[CANH BAO] Don vuot 500 kg. Hien khong co xe phu hop.\n";
    }
    if (ql.ThemDon(std::move(d))) {
        cout << "[THANH CONG] Da tao " << ma << " (" << tenLoai << ") | Cuoc tam tinh: "
             << fixed << setprecision(0) << cuoc << " VND | Du kien: "
             << fixed << setprecision(1) << tg << " gio.\n";
    }
}

void XuLyChonCachTinhCuoc(QuanLyGiaoHang &ql) {
    cout << "\n--- CHON CACH TINH CUOC ---\n";
    cout << "1. Theo can nang (8.000 VND/kg)\n";
    cout << "2. Theo khoang cach (12.000 + 5.000 VND/km)\n";
    cout << "3. Theo the tich quy doi (D*R*C/5000)\n";
    int c = DocSoNguyen("Chon chien luoc (1-3): ", 1, 3);
    if (c == 1) ql.ChonCachTinhCuoc(make_unique<TinhCuocTheoCanNang>());
    else if (c == 2) ql.ChonCachTinhCuoc(make_unique<TinhCuocTheoKhoangCach>());
    else ql.ChonCachTinhCuoc(make_unique<TinhCuocTheoTheTich>());
    cout << "[THANH CONG] Cach tinh cuoc hien tai: " << ql.getBoTinhCuoc().getTen() << endl;
}

void XuLyPhanCong(QuanLyGiaoHang &ql) {
    cout << "\n--- PHAN CONG SHIPPER ---\n";
    if (ql.getSoDon() == 0) { cout << "[THONG BAO] Chua co don hang nao! Hay tao don truoc.\n"; return; }
    ql.InDanhSachDon();
    ql.InDanhSachShipper();
    string maDon = DocChuoi("Nhap ma don hang: ");
    string maSP  = DocChuoi("Nhap ma shipper : ");
    ql.PhanCongShipper(maDon, maSP);
}

void XuLyCapNhatTrangThai(QuanLyGiaoHang &ql) {
    cout << "\n--- CAP NHAT TRANG THAI DON HANG ---\n";
    if (ql.getSoDon() == 0) { cout << "[THONG BAO] Chua co don hang nao!\n"; return; }
    ql.InDanhSachDon();
    string maDon = DocChuoi("Nhap ma don hang: ");
    int c = DocSoNguyen("Trang thai moi (1:Moi, 2:DangGiao, 3:DaGiao, 4:Huy): ", 1, 4);
    TrangThai ds[4] = { TrangThai::Moi, TrangThai::DangGiao, TrangThai::DaGiao, TrangThai::Huy };
    ql.CapNhatTrangThai(maDon, ds[c - 1]);
}

void XuLyTraCuu(QuanLyGiaoHang &ql) {
    cout << "\n--- TRA CUU DON HANG ---\n";
    cout << "1. Xem bang tat ca don hang\n2. Tra cuu theo ma don\n3. Loc theo trang thai\n";
    int c = DocSoNguyen("Chon (1-3): ", 1, 3);
    if (c == 1) ql.InDanhSachDon();
    else if (c == 2) {
        DonHang* d = ql.TimDonTheoMa(DocChuoi("Nhap ma don: "));
        if (d) d->XuatChiTiet(ql.getBoTinhCuoc());
        else cout << "[LOI] Khong tim thay don hang!\n";
    } else {
        int t = DocSoNguyen("Trang thai (1:Moi, 2:DangGiao, 3:DaGiao, 4:Huy): ", 1, 4);
        TrangThai ds[4] = { TrangThai::Moi, TrangThai::DangGiao, TrangThai::DaGiao, TrangThai::Huy };
        ql.TraCuuTheoTrangThai(ds[t - 1]);
    }
}

bool XuLyThoat(const QuanLyGiaoHang &ql) {
    if (!ql.LuuCSV()) {
        cout << "[LOI] Khong ghi duoc CSV. Kiem tra quyen ghi va dong tep dang mo.\n";
        return false;
    }
    cout << "Da luu du lieu CSV va thoat chuong trinh.\n";
    return true;
}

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
