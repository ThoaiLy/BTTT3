#pragma once

class cDiem{
    private:
        double dx, dy;
    public:
        cDiem();
        cDiem(double x, double y);
        cDiem(const cDiem &other);
        void Nhap();
        void Xuat() const;
        double getX() const;
        double getY() const;
        void setX(double x);
        void setY(double y);
        void TinhTien(double x, double y);
        void Quay(double goc);
        void ThuPhong(double k);
};