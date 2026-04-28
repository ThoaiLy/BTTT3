#include <iostream>
#include <cmath>
#include "cTamGiac.h"
#define EPS 1e-4

using namespace std;

/*Đầu vào: Hai điểm p1, p2
Đầu ra: Độ dài đoạn thẳng nối hai điểm
Chức năng: Tính độ dài đoạn thẳng giữa hai điểm*/
double cTamGiac::DoDai(const cDiem& p1, const cDiem& p2) const
{
    return sqrt(
        (p2.getX() - p1.getX()) * (p2.getX() - p1.getX()) +
        (p2.getY() - p1.getY()) * (p2.getY() - p1.getY())
    );
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Khởi tạo tam giác với ba đỉnh đều là (0,0)*/
cTamGiac::cTamGiac()
{
    A.setX(0); A.setY(0);
    B.setX(0); B.setY(0);
    C.setX(0); C.setY(0);
}

/*Đầu vào: Ba điểm a, b, c
Đầu ra: Không có
Chức năng: Khởi tạo tam giác với ba đỉnh là các điểm a, b, c*/
cTamGiac::cTamGiac(const cDiem& a, const cDiem& b, const cDiem& c)
{
   A = a;
   B = b;
   C = c;
}

/*Đầu vào: Đối tượng tam giác other
Đầu ra: Đối tượng tam giác được khởi tạo
Chức năng: Sao chép tam giác từ đối tượng other*/
cTamGiac::cTamGiac(const cTamGiac &other)
{
    A = other.A;
    B = other.B;
    C = other.C;
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Nhập tọa độ ba đỉnh của tam giác và kiểm tra tính hợp lệ*/
void cTamGiac::Nhap()
{
    while(true)
    {
        cout << "Nhập tọa độ điểm A\n";
        A.Nhap();
        cout << "Nhập tọa độ điểm B\n";
        B.Nhap();
        cout << "Nhập tọa độ điểm C\n";
        C.Nhap();
        if(LoaiTamGiac() == -1)
            cout << "Không phải tam giác, nhập lại!\n";
        else
            break;
    }
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Xuất tọa độ ba đỉnh của tam giác*/
void cTamGiac::Xuat() const
{
    cout << "Tọa độ điểm A là: "; A.Xuat();
    cout << "Tọa độ điểm B là: "; B.Xuat();
    cout << "Tọa độ điểm C là: "; C.Xuat();
}

/*Đầu vào: Không có
Đầu ra: Loại tam giác
Chức năng: Xác định loại tam giác*/
int cTamGiac::LoaiTamGiac() const
{
    double AB = DoDai(A, B);
    double AC = DoDai(A, C);
    double BC = DoDai(B, C);

    if(AB < EPS || AC < EPS || BC < EPS || AB + AC < BC + EPS || AB + BC < AC + EPS || AC + BC < AB + EPS)
        return -1; // Không là tam giác

    bool deu = (fabs(AB - BC) < EPS && fabs(AC - BC) < EPS);
    bool vuong = fabs(AB*AB + AC*AC - BC*BC) < EPS || fabs(AB*AB + BC*BC - AC*AC) < EPS || fabs(AC*AC + BC*BC - AB*AB) < EPS;
    bool can = fabs(AB - AC) < EPS || fabs(AB - BC) < EPS || fabs(AC - BC) < EPS;

    if(deu)
        return 4; //Đều
    else if(vuong && can)
        return 3; //Vuông cân
    else if(vuong)
        return 2; //Vuông
    else if(can)
        return 1; //Cân
    else
        return 0; //Thường
}

/*Đầu vào: Không có
Đầu ra: Chu vi tam giác
Chức năng: Tính chu vi tam giác*/
double cTamGiac::ChuVi() const
{
    double AB = DoDai(A, B);
    double AC = DoDai(A, C);
    double BC = DoDai(B, C);
    return AB + AC + BC;
}

/*Đầu vào: Không có
Đầu ra: Diện tích tam giác
Chức năng: Tính diện tích tam giác*/
double cTamGiac::DienTich() const
{
    double AB = DoDai(A, B);
    double AC = DoDai(A, C);
    double BC = DoDai(B, C);

    double p = (AB + AC + BC) / 2; //Tính nửa chu vi
    double S = p * (p - AB) * (p - AC) * (p - BC); //Công thức Heron để tính diện tích

    if(S < 0 && fabs(S) < EPS) S = 0; // fix sai số

    return sqrt(S);
}

/*Đầu vào: Độ tịnh tiến x, y
Đầu ra: Không có
Chức năng: Tịnh tiến tam giác*/
void cTamGiac::TinhTien(double x, double y)
{
    A.TinhTien(x, y);
    B.TinhTien(x, y);
    C.TinhTien(x, y);
}

/*Đầu vào: Góc quay
Đầu ra: Không có
Chức năng: Quay tam giác*/
void cTamGiac::Quay(double goc)
{
    A.Quay(goc);
    B.Quay(goc);
    C.Quay(goc);
}

/*Đầu vào: Hệ số thu phóng
Đầu ra: Không có
Chức năng: Thu phóng tam giác*/
void cTamGiac::ThuPhong(double k)
{
    A.ThuPhong(k);
    B.ThuPhong(k);
    C.ThuPhong(k);
}