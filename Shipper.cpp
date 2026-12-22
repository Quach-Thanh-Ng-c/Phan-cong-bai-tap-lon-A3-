#include "Shipper.h"
#include <iostream>
#include <iomanip>

using namespace std;

void Shipper::Xuat() const {
    cout << left << setw(8) << MaShipper << setw(22) << HoTen
         << setw(10) << getLoaiXe() << setw(8) << SoDonDaGiao
         << fixed << setprecision(0) << TongThuNhap << endl;
}
