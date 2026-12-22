# Dev-C++ 5.11: dung g++ ho tro C++17. May khac co the dung g++ trong PATH.
CXX = g++
ifneq ($(wildcard D:/w64devkit/bin/g++.exe),)
    CXX = D:/w64devkit/bin/g++.exe
endif
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic-errors
BIN = GiaoHang_Nhom04.exe
SRC = GiaoHang_Nhom04.cpp NhapLieu.cpp DonHang.cpp CachTinhCuoc.cpp Shipper.cpp QuanLyGiaoHang.cpp
HDR = NhapLieu.h DonHang.h CachTinhCuoc.h Shipper.h QuanLyGiaoHang.h

.PHONY: all clean rebuild
all: $(BIN)

$(BIN): $(SRC) $(HDR) Makefile
	$(CXX) $(CXXFLAGS) $(SRC) -o $(BIN)

clean:
	-cmd.exe /C "if exist $(BIN) del /Q $(BIN)"

rebuild: clean all
