#pragma once
#include "cDiem.h"

class cTamGiac{
    private:
        cDiem A, B, C;
        double DoDai(const cDiem& p1, const cDiem& p2) const;
    public:
        cTamGiac();
        cTamGiac(const cDiem& a, const cDiem& b, const cDiem& c);
        cTamGiac(const cTamGiac &other);
        void Nhap();
        void Xuat() const;
        int LoaiTamGiac() const;
        double ChuVi() const;
        double DienTich() const;
        void TinhTien(double x, double y);
        void Quay(double goc);
        void ThuPhong(double k);
};