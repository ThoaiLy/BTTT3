#pragma once
#include <string>

class cNhanVienSX{
    private:
        std::string MaNV;
        std::string HoTen;
        int Ngay;
        int Thang;
        int Nam;
        int SanLuong;
        int Gia;
    
        bool CheckMaNV(const std::string &ma) const;
        bool CheckHoTen(const std::string &name) const;
        bool CheckNgay(int d, int m, int y) const;
        int NhapGT(std::string thongBao, bool duong = false);
    public:
        cNhanVienSX();
        cNhanVienSX(std::string ma, std::string ten, int ngay, int thang, int nam, int sl, int gia);
        cNhanVienSX(const cNhanVienSX &other);
        void Nhap();
        void Xuat() const;
        std::string getMaNv() const;
        std::string getHoTen() const;
        int getNgay() const;
        int getThang() const;
        int getNam() const;
        int getSanLuong() const;
        int getGia() const;
        void setMaNv(std::string ma);
        void setHoTen(std::string ten);
        void setNgay(int ngay);
        void setThang(int thang);
        void setNam(int nam);
        void setSanLuong(int sl);
        void setGia(int gia);
        int Luong() const;
};