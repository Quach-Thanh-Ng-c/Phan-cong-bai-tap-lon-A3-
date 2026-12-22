@echo off
setlocal
cd /d "%~dp0"
set "CXX=g++"
if exist "D:\w64devkit\bin\g++.exe" set "CXX=D:\w64devkit\bin\g++.exe"
"%CXX%" -std=c++17 -Wall -Wextra -pedantic-errors GiaoHang_Nhom04.cpp NhapLieu.cpp DonHang.cpp CachTinhCuoc.cpp Shipper.cpp QuanLyGiaoHang.cpp -o GiaoHang_Nhom04.exe
if errorlevel 1 (
    echo Khong bien dich duoc. Can g++ ho tro C++17. Xem README.md.
    pause
    exit /b 1
)
GiaoHang_Nhom04.exe
pause
