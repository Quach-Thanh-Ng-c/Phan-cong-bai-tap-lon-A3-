#include "QuanLyGiaoHang.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <utility>

using namespace std;

void QuanLyGiaoHang::InTieuDeDon() const {
    cout << "\n" << left << setw(8) << "MaDon" << setw(15) << "LoaiDichVu"
         << setw(16) << "NguoiGui" << setw(16) << "NguoiNhan"
         << setw(8) << "KL(kg)" << setw(7) << "KM"
         << setw(10) << "TrangThai" << setw(7) << "MaSP" << "Cuoc(VND)\n";
    cout << string(97, '-') << endl;
}

QuanLyGiaoHang::QuanLyGiaoHang()
    : BoTinhCuoc(make_unique<TinhCuocTheoTheTich>()) {
    DsShipper.push_back(make_unique<ShipperXeMay>("SP01", "Le Van Minh"));
    DsShipper.push_back(make_unique<ShipperXeMay>("SP02", "Pham Thu Ha"));
    DsShipper.push_back(make_unique<ShipperXeTai>("SP03", "Hoang Quoc Cuong"));
}

bool QuanLyGiaoHang::ThemDon(unique_ptr<DonHang> d) {
    if (!d || TimDonTheoMa(d->getMaDon())) {
        cout << "[LOI NGHIEP VU] Don khong hop le hoac trung ma!\n";
        return false;
    }
    if (DsDon.size() >= 100) {
        cout << "[LOI NGHIEP VU] Khong the them don vi danh sach day!\n";
        return false;
    }
    DsDon.push_back(std::move(d));
    return true;
}

void QuanLyGiaoHang::ChonCachTinhCuoc(unique_ptr<CachTinhCuoc> ct) {
    if (ct) BoTinhCuoc = std::move(ct);
}

// Cac ham tim kiem chi tra ve con tro de su dung, khong giao quyen so huu.
DonHang *QuanLyGiaoHang::TimDonTheoMa(const string &ma) const {
    for (const auto &don : DsDon) {
        if (don->getMaDon() == ma) return don.get();
    }
    return nullptr;
}

Shipper *QuanLyGiaoHang::TimShipperTheoMa(const string &ma) const {
    for (const auto &sp : DsShipper) {
        if (sp->getMaShipper() == ma) return sp.get();
    }
    return nullptr;
}

bool QuanLyGiaoHang::PhanCongShipper(string MaDon, string MaSP) {
    DonHang* Don = TimDonTheoMa(MaDon);
    Shipper* sp  = TimShipperTheoMa(MaSP);
    if (!Don || !sp) { cout << "[LOI] Khong tim thay ma don hoac ma shipper!\n"; return false; }
    if (!sp->coTheNhan(*Don)) { // Goi ham ao da hinh
        cout << "[LOI NGHIEP VU] Shipper " << MaSP << " (" << sp->getLoaiXe()
             << ") KHONG THE nhan don " << MaDon << "!\n";
        return false;
    }
    double cuoc = Don->tinhCuoc(*BoTinhCuoc);
    if (!Don->ChuyenTrangThai(TrangThai::DangGiao, MaSP, cuoc)) return false;
    cout << "[THANH CONG] Da phan cong " << MaSP << " giao don " << MaDon
         << " | Cuoc chot: " << fixed << setprecision(0) << cuoc << " VND.\n";
    return true;
}

bool QuanLyGiaoHang::CapNhatTrangThai(string MaDon, TrangThai moi) {
    DonHang* Don = TimDonTheoMa(MaDon);
    if (!Don) { cout << "[LOI] Khong tim thay don hang " << MaDon << "!\n"; return false; }
    if (!Don->ChuyenTrangThai(moi)) return false;

    cout << "[THANH CONG] Cap nhat " << MaDon << " -> " << TrangThaiToString(moi) << ".";
    if (moi == TrangThai::DaGiao) {
        Shipper* sp = TimShipperTheoMa(Don->getMaShipper());
        if (sp) {
            double tl = sp->TinhThuLao(Don->getCuocChot());
            sp->GhiNhanHoanThanh(tl);
            cout << " Cong thu lao +" << fixed << setprecision(0) << tl << " VND cho " << sp->getMaShipper() << ".";
        }
    }
    cout << endl;
    return true;
}

void QuanLyGiaoHang::InDanhSachDon() const {
    if (DsDon.empty()) { cout << "(Chua co don hang nao trong he thong.)\n"; return; }
    InTieuDeDon();
    for (const auto &don : DsDon) don->Xuat(*BoTinhCuoc);
    cout << string(97, '-') << endl;
}

void QuanLyGiaoHang::InDanhSachShipper() const {
    cout << "\n" << left << setw(8) << "MaSP" << setw(22) << "HoTen"
         << setw(10) << "LoaiXe" << setw(8) << "SoDon" << "ThuNhap(VND)\n";
    cout << string(60, '-') << endl;
    for (const auto &sp : DsShipper) sp->Xuat();
    cout << string(60, '-') << endl;
}

void QuanLyGiaoHang::TraCuuTheoTrangThai(TrangThai tt) const {
    InTieuDeDon();
    int dem = 0;
    for (const auto &don : DsDon)
        if (don->getTrangThai() == tt) { don->Xuat(*BoTinhCuoc); dem++; }
    cout << string(97, '-') << endl;
    if (dem == 0) cout << "(Khong co don hang nao o trang thai " << TrangThaiToString(tt) << ".)\n";
}

void QuanLyGiaoHang::ThongKeTheoShipper() const {
    cout << "\n--- THONG KE THU NHAP THEO SHIPPER ---";
    InDanhSachShipper();
    int tongDon = 0; double tongTien = 0;
    for (const auto &sp : DsShipper) {
        tongDon += sp->getSoDonDaGiao();
        tongTien += sp->getTongThuNhap();
    }
    cout << left << setw(40) << "TONG CONG" << setw(8) << tongDon
         << fixed << setprecision(0) << tongTien << " VND\n";
}

void QuanLyGiaoHang::ThongKeTheoDichVu() const {
    string ten[4] = {"Don Thuong", "Don Nhanh", "Don Hoa Toc", "Don Cong Kenh"};
    int tong[4] = {0}, da[4] = {0}, dang[4] = {0}, huy[4] = {0};
    double dt[4] = {0};
    for (const auto &don : DsDon) {
        int k = don->getMaLoai() - 1;
        tong[k]++;
        if (don->getTrangThai() == TrangThai::DaGiao) {
            da[k]++;
            if (don->getCuocChot() > 0) {
                dt[k] += don->getCuocChot();
            } else {
                dt[k] += don->tinhCuoc(*BoTinhCuoc);
            }
        } else if (don->getTrangThai() == TrangThai::DangGiao) dang[k]++;
        else if (don->getTrangThai() == TrangThai::Huy) huy[k]++;
    }
    cout << "\n--- THONG KE DOANH THU THEO LOAI DICH VU ---\n"
         << left << setw(15) << "LoaiDichVu" << setw(7) << "Tong" << setw(9) << "DaGiao"
         << setw(11) << "DangGiao" << setw(6) << "Huy" << "DoanhThu(VND)\n"
         << string(62, '-') << endl;
    int t1 = 0, t2 = 0, t3 = 0, t4 = 0; double tDT = 0;
    for (int k = 0; k < 4; k++) {
        cout << left << setw(15) << ten[k] << setw(7) << tong[k] << setw(9) << da[k]
             << setw(11) << dang[k] << setw(6) << huy[k] << fixed << setprecision(0) << dt[k] << endl;
        t1 += tong[k]; t2 += da[k]; t3 += dang[k]; t4 += huy[k]; tDT += dt[k];
    }
    cout << string(62, '-') << endl
         << left << setw(15) << "TONG CONG" << setw(7) << t1 << setw(9) << t2
         << setw(11) << t3 << setw(6) << t4 << fixed << setprecision(0) << tDT << " VND\n";
}

// Bao ve ky tu phan cach trong ten, dia chi va ma don.
static string OCSV(const string &s) {
    if (s.find_first_of(";\"\r\n") == string::npos) return s;
    string kq = "\"";
    for (char c : s) {
        if (c == '"') kq += '"';
        kq += c;
    }
    return kq + '"';
}

bool QuanLyGiaoHang::LuuCSV() const {
    ofstream f1("donhang.csv"), f2("shipper.csv");
    if (!f1 || !f2) return false;
    f1 << "MaDon;Loai;TenGui;SDTGui;DCGui;TenNhan;SDTNhan;DCNhan;Kg;Dai;Rong;Cao;Km;TrangThai;MaShipper\n";
    for (const auto &d : DsDon) {
        f1 << OCSV(d->getMaDon()) << ";" << d->getMaLoai() << ";"
           << OCSV(d->getNguoiGui().getHoTen()) << ";" << OCSV(d->getNguoiGui().getSoDienThoai()) << ";" << OCSV(d->getNguoiGui().getDiaChi()) << ";"
           << OCSV(d->getNguoiNhan().getHoTen()) << ";" << OCSV(d->getNguoiNhan().getSoDienThoai()) << ";" << OCSV(d->getNguoiNhan().getDiaChi()) << ";"
           << d->getKhoiLuongKg() << ";" << d->getDaiCm() << ";" << d->getRongCm() << ";" << d->getCaoCm() << ";"
           << d->getKhoangCachKm() << ";" << TrangThaiToString(d->getTrangThai()) << ";" << d->getMaShipper() << "\n";
    }
    f2 << "MaShipper;LoaiXe;HoTen;SoDonDaGiao;TongThuNhap\n";
    for (const auto &s : DsShipper) {
        string loaiXe;
        if (s->getLoaiXe() == "Xe may") {
            loaiXe = "XeMay";
        } else {
            loaiXe = "XeTai";
        }
        f2 << s->getMaShipper() << ";" << loaiXe << ";"
           << s->getHoTen() << ";" << s->getSoDonDaGiao() << ";" << fixed << setprecision(0) << s->getTongThuNhap() << "\n";
    }
    f1.close();
    f2.close();
    return !f1.fail() && !f2.fail();
}
