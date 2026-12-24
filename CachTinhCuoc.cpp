#include "CachTinhCuoc.h"
#include "DonHang.h"
#include <iostream>

using namespace std;

double TinhCuocTheoCanNang::Tinh(const DonHang &Don) const {
    double kl = Don.getKhoiLuongKg();
    if (kl < 1.0) kl = 1.0;
    return kl * DonGiaKg;
}

double TinhCuocTheoKhoangCach::Tinh(const DonHang &Don) const {
    return PhiMoCua + Don.getKhoangCachKm() * DonGiaKm;
}

double TinhCuocTheoTheTich::Tinh(const DonHang &Don) const {
    double kl = Don.getKhoiLuongQuyDoi();
    if (Don.getKhoiLuongKg() > kl) kl = Don.getKhoiLuongKg();
    if (kl < 1.0) kl = 1.0;
    return kl * DonGiaKg;
}
