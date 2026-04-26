#pragma once
#include "cNhanVienSX.h"

class cDSNV{
    private:
        int n;
        cNhanVienSX *NhanVien;
    public:
        cDSNV();
        cDSNV(int soluong);
        cDSNV(const cDSNV &other);
        ~cDSNV();
        void Nhap();
        void Xuat() const;
        void NVLuongThapNhat() const;
        int TongLuong() const;
        void NVLonTuoiNhat() const;
        void SapXep();
};