#ifndef QUANLYGIAOHANG_H
#define QUANLYGIAOHANG_H

#include "DonHang.h"
#include "Shipper.h"
#include <memory>
#include <vector>
#include <iostream>

using namespace std;

class QuanLyGiaoHang {
private:
    vector<unique_ptr<DonHang>> DsDon;
    vector<unique_ptr<Shipper>> DsShipper;
    unique_ptr<CachTinhCuoc> BoTinhCuoc;
    void InTieuDeDon() const;
public:
    QuanLyGiaoHang();
    int getSoDon() const { return static_cast<int>(DsDon.size()); }
    const CachTinhCuoc &getBoTinhCuoc() const { return *BoTinhCuoc; }
    bool ThemDon(unique_ptr<DonHang> d);
    void ChonCachTinhCuoc(unique_ptr<CachTinhCuoc> ct);
    DonHang *TimDonTheoMa(const string &ma) const;
    Shipper *TimShipperTheoMa(const string &ma) const;
    bool PhanCongShipper(string MaDon, string MaSP);
    bool CapNhatTrangThai(string MaDon, TrangThai moi);
    void InDanhSachDon() const;
    void InDanhSachShipper() const;
    void TraCuuTheoTrangThai(TrangThai tt) const;
    void ThongKeTheoShipper() const;
    void ThongKeTheoDichVu() const;
    bool LuuCSV() const;
};

#endif
