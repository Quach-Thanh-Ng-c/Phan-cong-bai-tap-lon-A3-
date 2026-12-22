#include "DonHang.h"
#include "NhapLieu.h"
#include <iostream>
#include <iomanip>

using namespace std;

string TrangThaiToString(TrangThai tt) {
    if (tt == TrangThai::Moi)      return "Moi";
    if (tt == TrangThai::DangGiao) return "DangGiao";
    if (tt == TrangThai::DaGiao)   return "DaGiao";
    return "Huy";
}

void KhachHang::Nhap(string tieuDe) {
    cout << tieuDe << endl;
    HoTen       = DocChuoi("  Ho ten        : ");
    SoDienThoai = DocChuoi("  So dien thoai : ");
    DiaChi      = DocChuoi("  Dia chi       : ");
}

DonHang::DonHang()
    : KhoiLuongKg(0), DaiCm(0), RongCm(0), CaoCm(0), KhoangCachKm(0),
      CuocChot(0), trangThai(TrangThai::Moi) {}

void DonHang::Nhap(string ma) {
    MaDon = ma;
    NguoiGui.Nhap("-- Nguoi gui --");
    NguoiNhan.Nhap("-- Nguoi nhan --");
    KhoiLuongKg  = DocSoThuc("Khoi luong (kg) : ", 0.01, 10000);
    DaiCm        = DocSoThuc("Chieu dai (cm)  : ", 0.1, 1000);
    RongCm       = DocSoThuc("Chieu rong (cm) : ", 0.1, 1000);
    CaoCm        = DocSoThuc("Chieu cao (cm)  : ", 0.1, 1000);
    KhoangCachKm = DocSoThuc("Khoang cach (km): ", 0.1, 5000);
}

// Chi cap nhat ma shipper va cuoc khi buoc chuyen duoc chap nhan.
bool DonHang::ChuyenTrangThai(TrangThai moi, const string &maSP, double cuoc) {
    bool hopLe = false;
    if (trangThai == TrangThai::Moi) {
        hopLe = (moi == TrangThai::DangGiao || moi == TrangThai::Huy);
    } else if (trangThai == TrangThai::DangGiao) {
        hopLe = (moi == TrangThai::DaGiao || moi == TrangThai::Huy);
    }
    if (!hopLe) {
        cout << "[LOI NGHIEP VU] Chuyen trang thai khong hop le: "
             << TrangThaiToString(trangThai) << " -> " << TrangThaiToString(moi) << "!\n";
        return false;
    }
    if (moi == TrangThai::DangGiao) {
        if (maSP.empty() || cuoc <= 0) {
            cout << "[LOI NGHIEP VU] Don chua phan cong shipper (chon muc 3)!\n";
            return false;
        }
        MaShipper = maSP;
        CuocChot = cuoc;
    }
    trangThai = moi;
    return true;
}

void DonHang::Xuat(const CachTinhCuoc &ct) const {
    double cuoc;
    if (CuocChot > 0) {
        cuoc = CuocChot;
    } else {
        cuoc = tinhCuoc(ct);
    }

    string maHienThi;
    if (MaShipper == "") {
        maHienThi = "-";
    } else {
        maHienThi = MaShipper;
    }

    cout << left  << setw(8)  << MaDon.substr(0, 7)
         << setw(15) << getLoaiDichVu()
         << setw(16) << NguoiGui.getHoTen().substr(0, 15)
         << setw(16) << NguoiNhan.getHoTen().substr(0, 15)
         << fixed << setprecision(1)
         << setw(8)  << KhoiLuongKg
         << setw(7)  << KhoangCachKm
         << setw(10) << TrangThaiToString(trangThai)
         << setw(7)  << maHienThi
         << fixed << setprecision(0) << cuoc << endl;
}

void DonHang::XuatChiTiet(const CachTinhCuoc &ct) const {
    double cuoc;
    if (CuocChot > 0) {
        cuoc = CuocChot;
    } else {
        cuoc = tinhCuoc(ct);
    }

    cout << "--------------------------------------------------\n";
    cout << "Ma don     : " << MaDon << " (" << getLoaiDichVu() << ")\n";
    cout << "Trang thai : " << TrangThaiToString(trangThai) << " | Shipper: ";
    if (MaShipper == "") {
        cout << "Chua phan cong" << endl;
    } else {
        cout << MaShipper << endl;
    }
    cout << "Nguoi gui  : " << NguoiGui << endl;
    cout << "Nguoi nhan : " << NguoiNhan << endl;
    cout << fixed << setprecision(1);
    cout << "Khoi luong : " << KhoiLuongKg << " kg (Quy doi: " << getKhoiLuongQuyDoi() << " kg)\n";
    cout << "Kich thuoc : " << DaiCm << "x" << RongCm << "x" << CaoCm
         << " cm | Khoang cach: " << KhoangCachKm << " km\n";
    cout << "Cuoc phi   : " << fixed << setprecision(0) << cuoc
         << " VND | Du kien: " << fixed << setprecision(1) << thoiGianDuKien() << " gio\n";
    cout << "--------------------------------------------------\n";
}

unique_ptr<DonHang> DonHangFactory::TaoDonHang(int loai) {
    if (loai == 1) return make_unique<DonThuong>();
    if (loai == 2) return make_unique<DonNhanh>();
    if (loai == 3) return make_unique<DonHoaToc>();
    if (loai == 4) return make_unique<DonCongKenh>();
    return nullptr;
}
