#pragma once

class cDaThuc{
    private:
        int n;
        double *heso;
    public:
        cDaThuc();
        cDaThuc(int b);
        cDaThuc(const cDaThuc &other);
        ~cDaThuc();
        void Nhap();
        void Xuat() const;
        double TinhGiaTri(int x) const;
        cDaThuc Cong(const cDaThuc &other) const;
        cDaThuc Tru(const cDaThuc &other) const;
};