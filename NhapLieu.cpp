#include "NhapLieu.h"
#include <iostream>
#include <sstream>
#include <stdexcept>

using namespace std;

string DocChuoi(string nhac) {
    string s;
    while (true) {
        cout << nhac;
        if (!getline(cin, s)) {
            throw runtime_error("Het du lieu nhap. Ket thuc chuong trinh.");
        }
        int l = 0, r = (int)s.size() - 1;
        while (l <= r && (s[l] == ' ' || s[l] == '\t' || s[l] == '\r')) l++;
        while (r >= l && (s[r] == ' ' || s[r] == '\t' || s[r] == '\r')) r--;
        if (l <= r) return s.substr(l, r - l + 1);
        cout << "[LOI] Khong duoc de trong! Vui long nhap lai.\n";
    }
}

int DocSoNguyen(string nhac, int minVal, int maxVal) {
    while (true) {
        string line = DocChuoi(nhac);
        istringstream iss(line);
        int val; char du;
        if ((iss >> val) && !(iss >> du) && val >= minVal && val <= maxVal)
            return val;
        cout << "[LOI] Nhap so nguyen hop le trong [" << minVal << ", " << maxVal << "]!\n";
    }
}

double DocSoThuc(string nhac, double minVal, double maxVal) {
    while (true) {
        string line = DocChuoi(nhac);
        istringstream iss(line);
        double val; char du;
        if ((iss >> val) && !(iss >> du) && val >= minVal && val <= maxVal)
            return val;
        cout << "[LOI] Nhap so thuc hop le trong [" << minVal << ", " << maxVal << "]!\n";
    }
}
