#ifndef QUANLYGIAOHANG_H
#define QUANLYGIAOHANG_H

#include "DonHang.h"
#include "Shipper.h"
#include <memory>
#include <vector>

class QuanLyGiaoHang {
private:
    std::vector<std::unique_ptr<DonHang>> DsDon;
    std::vector<std::unique_ptr<Shipper>> DsShipper;
    std::unique_ptr<CachTinhCuoc> BoTinhCuoc;
    void InTieuDeDon() const;
public:
    QuanLyGiaoHang();
    int getSoDon() const { return static_cast<int>(DsDon.size()); }
    const CachTinhCuoc &getBoTinhCuoc() const { return *BoTinhCuoc; }
    bool ThemDon(std::unique_ptr<DonHang> d);
    void ChonCachTinhCuoc(std::unique_ptr<CachTinhCuoc> ct);
    DonHang *TimDonTheoMa(const std::string &ma) const;
    Shipper *TimShipperTheoMa(const std::string &ma) const;
    bool PhanCongShipper(std::string MaDon, std::string MaSP);
    bool CapNhatTrangThai(std::string MaDon, TrangThai moi);
    void InDanhSachDon() const;
    void InDanhSachShipper() const;
    void TraCuuTheoTrangThai(TrangThai tt) const;
    void ThongKeTheoShipper() const;
    void ThongKeTheoDichVu() const;
    bool LuuCSV() const;
};

#endif
