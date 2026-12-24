#ifndef DONHANG_H
#define DONHANG_H

#include "CachTinhCuoc.h"
#include <memory>
#include <ostream>
#include <string>
#include <iostream>

using namespace std;

enum class TrangThai { Moi, DangGiao, DaGiao, Huy };
string TrangThaiToString(TrangThai tt);

class KhachHang {
private:
    string HoTen, SoDienThoai, DiaChi;
public:
    KhachHang(string ten = "", string sdt = "", string dc = "")
        : HoTen(ten), SoDienThoai(sdt), DiaChi(dc) {}
    void Nhap(string tieuDe);
    string getHoTen() const { return HoTen; }
    string getSoDienThoai() const { return SoDienThoai; }
    string getDiaChi() const { return DiaChi; }
    bool operator==(const KhachHang &o) const {
        return SoDienThoai == o.SoDienThoai && HoTen == o.HoTen;
    }
    friend ostream& operator<<(ostream &os, const KhachHang &kh) {
        return os << kh.HoTen << " (" << kh.SoDienThoai << ") - " << kh.DiaChi;
    }
};

class DonHang {
protected:
    string MaDon, MaShipper;
    KhachHang NguoiGui, NguoiNhan;
    double KhoiLuongKg, DaiCm, RongCm, CaoCm, KhoangCachKm, CuocChot;
private:
    TrangThai trangThai;
public:
    DonHang();
    virtual ~DonHang() = default;
    void Nhap(string ma);
    virtual double tinhCuoc(const CachTinhCuoc &ct) const = 0;
    virtual double thoiGianDuKien() const = 0;
    virtual string getLoaiDichVu() const = 0;
    virtual int getMaLoai() const = 0;
    virtual bool LaDonCongKenh() const { return false; }

    string getMaDon() const { return MaDon; }
    KhachHang getNguoiGui() const { return NguoiGui; }
    KhachHang getNguoiNhan() const { return NguoiNhan; }
    double getKhoiLuongKg() const { return KhoiLuongKg; }
    double getDaiCm() const { return DaiCm; }
    double getRongCm() const { return RongCm; }
    double getCaoCm() const { return CaoCm; }
    double getKhoangCachKm() const { return KhoangCachKm; }
    TrangThai getTrangThai() const { return trangThai; }
    string getMaShipper() const { return MaShipper; }
    double getCuocChot() const { return CuocChot; }

    double getKhoiLuongQuyDoi() const { return (DaiCm * RongCm * CaoCm) / 5000.0; }
    double getKichThuocLonNhat() const {
        double m = DaiCm;
        if (RongCm > m) m = RongCm;
        if (CaoCm > m) m = CaoCm;
        return m;
    }

    bool ChuyenTrangThai(TrangThai moi, const string &maSP = "", double cuoc = 0);
    bool operator<(const DonHang &o) const { return MaDon < o.MaDon; }
    void Xuat(const CachTinhCuoc &ct) const;
    void XuatChiTiet(const CachTinhCuoc &ct) const;
};

class DonThuong : public DonHang {
protected:
    double HeSoDichVu;
public:
    DonThuong() : DonHang(), HeSoDichVu(1.0) {}
    double tinhCuoc(const CachTinhCuoc &ct) const override { return ct.Tinh(*this) * HeSoDichVu; }
    double thoiGianDuKien() const override { return 24.0 + KhoangCachKm * 0.5; }
    string getLoaiDichVu() const override { return "Don Thuong"; }
    int getMaLoai() const override { return 1; }
};

class DonNhanh : public DonThuong {
protected:
    double HeSoNhanh, PhuPhiNhanh;
public:
    DonNhanh() : DonThuong(), HeSoNhanh(1.35), PhuPhiNhanh(10000) {}
    double tinhCuoc(const CachTinhCuoc &ct) const override { return DonThuong::tinhCuoc(ct) * HeSoNhanh + PhuPhiNhanh; }
    double thoiGianDuKien() const override { return 8.0 + KhoangCachKm * 0.25; }
    string getLoaiDichVu() const override { return "Don Nhanh"; }
    int getMaLoai() const override { return 2; }
};

class DonHoaToc : public DonNhanh {
    double HeSoHoaToc, PhuPhiHoaToc;
public:
    DonHoaToc() : DonNhanh(), HeSoHoaToc(1.35), PhuPhiHoaToc(25000) {}
    double tinhCuoc(const CachTinhCuoc &ct) const override { return DonNhanh::tinhCuoc(ct) * HeSoHoaToc + PhuPhiHoaToc; }
    double thoiGianDuKien() const override {
        double tg = 1.5 + KhoangCachKm * 0.08;
        if (tg < 1.0) {
            return 1.0;
        } else {
            return tg;
        }
    }
    string getLoaiDichVu() const override { return "Don Hoa Toc"; }
    int getMaLoai() const override { return 3; }
};

class DonCongKenh : public DonHang {
    double HeSoCongKenh, PhuPhiCongKenh;
public:
    DonCongKenh() : DonHang(), HeSoCongKenh(1.5), PhuPhiCongKenh(50000) {}
    double tinhCuoc(const CachTinhCuoc &ct) const override { return ct.Tinh(*this) * HeSoCongKenh + PhuPhiCongKenh; }
    double thoiGianDuKien() const override { return 18.0 + KhoangCachKm * 0.4; }
    bool LaDonCongKenh() const override { return true; }
    string getLoaiDichVu() const override { return "Don Cong Kenh"; }
    int getMaLoai() const override { return 4; }
};

class DonHangFactory {
public:
    static unique_ptr<DonHang> TaoDonHang(int loai);
};

#endif
