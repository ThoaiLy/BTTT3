#pragma once
#include "cDiem.h"

class cDaGiac{
    private:
        int n;
        cDiem *ds;

        double DoDai(const cDiem& p1, const cDiem& p2) const;
        double TichVoHuong(const cDiem &a, const cDiem &b, const cDiem &c) const;
        double TichCoHuong(const cDiem &a, const cDiem &b, const cDiem &c) const;
        double CosGoc(const cDiem &a, const cDiem &b, const cDiem &c) const;
        bool LaDaGiacDeu() const;
        bool LaDaGiacLoi() const;
    public:
        cDaGiac();
        cDaGiac(int size);
        cDaGiac(const cDaGiac &other);
        ~cDaGiac();
        void Nhap();
        void Xuat() const;
        int LoaiDaGiac() const;
        double ChuVi() const;
        double DienTich() const;
        void TinhTien(double x, double y);
        void Quay(double goc);
        void ThuPhong(double k);
};