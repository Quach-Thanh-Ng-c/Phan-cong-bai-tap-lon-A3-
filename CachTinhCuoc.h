#ifndef CACHTINHCUOC_H
#define CACHTINHCUOC_H

#include <string>
#include <iostream>

using namespace std;

class DonHang;

class CachTinhCuoc {
public:
    virtual ~CachTinhCuoc() {}
    virtual double Tinh(const DonHang &Don) const = 0;
    virtual string getTen() const = 0;
};

class TinhCuocTheoCanNang : public CachTinhCuoc {
    double DonGiaKg;
public:
    TinhCuocTheoCanNang() : DonGiaKg(8000) {}
    double Tinh(const DonHang &Don) const override;
    string getTen() const override { return "Theo Can Nang"; }
};

class TinhCuocTheoKhoangCach : public CachTinhCuoc {
    double PhiMoCua, DonGiaKm;
public:
    TinhCuocTheoKhoangCach() : PhiMoCua(12000), DonGiaKm(5000) {}
    double Tinh(const DonHang &Don) const override;
    string getTen() const override { return "Theo Khoang Cach"; }
};

class TinhCuocTheoTheTich : public CachTinhCuoc {
    double DonGiaKg;
public:
    TinhCuocTheoTheTich() : DonGiaKg(8000) {}
    double Tinh(const DonHang &Don) const override;
    string getTen() const override { return "Theo The Tich Quy Doi"; }
};

#endif
