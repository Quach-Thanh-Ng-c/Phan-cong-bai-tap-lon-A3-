#ifndef SHIPPER_H
#define SHIPPER_H

#include "DonHang.h"
#include <string>
#include <iostream>

using namespace std;

class Shipper {
protected:
    string MaShipper, HoTen;
    double TongThuNhap;
    int SoDonDaGiao;
public:
    Shipper(string ma = "", string ten = "")
        : MaShipper(ma), HoTen(ten), TongThuNhap(0), SoDonDaGiao(0) {}
    virtual ~Shipper() = default;
    virtual bool coTheNhan(const DonHang &Don) const = 0;
    virtual double TinhThuLao(double Cuoc) const = 0;
    virtual string getLoaiXe() const = 0;

    void GhiNhanHoanThanh(double ThuLao) { TongThuNhap += ThuLao; SoDonDaGiao++; }
    string getMaShipper() const { return MaShipper; }
    string getHoTen() const { return HoTen; }
    double getTongThuNhap() const { return TongThuNhap; }
    int getSoDonDaGiao() const { return SoDonDaGiao; }
    void Xuat() const;
};

class ShipperXeMay : public Shipper {
protected:
    double maxKhoiLuongKg, maxCanhCm, TiLeThuLao;
public:
    ShipperXeMay(string ma, string ten) : Shipper(ma, ten) {
        maxKhoiLuongKg = 20; maxCanhCm = 60; TiLeThuLao = 0.65;
    }
    bool coTheNhan(const DonHang &Don) const override {
        return !Don.LaDonCongKenh() && Don.getKhoiLuongKg() <= maxKhoiLuongKg
            && Don.getKichThuocLonNhat() <= maxCanhCm;
    }
    double TinhThuLao(double Cuoc) const override { return Cuoc * TiLeThuLao; }
    string getLoaiXe() const override { return "Xe may"; }
};

class ShipperXeTai : public ShipperXeMay {
public:
    ShipperXeTai(string ma, string ten) : ShipperXeMay(ma, ten) {
        maxKhoiLuongKg = 500; TiLeThuLao = 0.70;
    }
    bool coTheNhan(const DonHang &Don) const override {
        return (Don.LaDonCongKenh() || Don.getKhoiLuongKg() > 20 || Don.getKichThuocLonNhat() > maxCanhCm)
            && Don.getKhoiLuongKg() <= maxKhoiLuongKg;
    }
    string getLoaiXe() const override { return "Xe tai"; }
};

#endif
