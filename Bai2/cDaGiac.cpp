#include <iostream>
#include <cmath>
#include "cDaGiac.h"
#define EPS 1e-4

using namespace std;

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Khởi tạo một đa giác rỗng*/
cDaGiac::cDaGiac()
{
    n = 0;
    ds = NULL;
}

/*Đầu vào: Số đỉnh của đa giác
Đầu ra: Không có
Chức năng: Khởi tạo một đa giác với số đỉnh cho trước*/
cDaGiac::cDaGiac(int size)
{
    n = size;
    ds = new cDiem[n];
}

/*Đầu vào: Một đối tượng cDaGiac khác
Đầu ra: Không có
Chức năng: Sao chép đa giác*/
cDaGiac::cDaGiac(const cDaGiac &other)
{
    n = other.n;
    ds = new cDiem[n];
    for (int i = 0; i < n; i++)
        ds[i] = other.ds[i];
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Giải phóng bộ nhớ bằng cách hủy tất cả các đỉnh của đa giác*/
cDaGiac::~cDaGiac()
{
    delete[] ds;
    ds = NULL;
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Nhập và kiểm tra tọa độ các đỉnh của đa giác*/
void cDaGiac::Nhap()
{
    cout << "Nhập số đỉnh: ";
    while(true)
    {
        cin >> n;
        if(cin.fail() || cin.peek() != '\n' || n < 3)
        {
            cout << "Dữ liệu nhập không hợp lệ. Vui lòng nhập lại: ";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        break;
    }

    delete[] ds;
    ds = new cDiem[n];
    for (int i = 0; i < n; i++)
    {
        cout << "Nhập đỉnh thứ " << i + 1 << ":\n";
        ds[i].Nhap();
    }
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Xuất tọa độ các đỉnh của đa giác*/
void cDaGiac::Xuat() const
{
    for (int i = 0; i < n; i++)
    {
        cout << "Đỉnh thứ " << i + 1 << ": ";
        ds[i].Xuat();
    }
}

/*Đầu vào: Hai điểm p1, p2
Đầu ra: Độ dài đoạn thẳng nối hai điểm
Chức năng: Tính độ dài đoạn thẳng nối hai điểm*/
double cDaGiac::DoDai(const cDiem& p1, const cDiem& p2) const
{
    return sqrt(
        (p2.getX() - p1.getX()) * (p2.getX() - p1.getX()) +
        (p2.getY() - p1.getY()) * (p2.getY() - p1.getY())
    );
}

/*Đầu vào: Ba điểm a, b, c
Đầu ra: Tích vô hướng của 2 vector tạo bởi ba điểm
Chức năng: Tính tích vô hướng của 2 vector*/
double cDaGiac::TichVoHuong(const cDiem &a, const cDiem &b, const cDiem &c) const
{
    return (a.getX() - b.getX()) * (c.getX() - b.getX()) 
         + (a.getY() - b.getY()) * (c.getY() - b.getY());
}

/*Đầu vào: Ba điểm a, b, c
Đầu ra: Cosin của góc tạo bởi 2 vector tạo bởi ba điểm
Chức năng: Tính cosin 2 vector*/
double cDaGiac::CosGoc(const cDiem &a, const cDiem &b, const cDiem &c) const
{
    double tichVoHuong = TichVoHuong(a, b, c);
    double BA = DoDai(b, a);
    double BC = DoDai(b, c);

    if(BA * BC < EPS) return 1; // tránh chia 0

    return tichVoHuong / (BA * BC);
}

/*Đầu vào: Ba điểm a, b, c
Đầu ra: Tích có hướng của ba điểm
Chức năng: Tính tích có hướng của ba điểm*/
double cDaGiac::TichCoHuong(const cDiem &a, const cDiem &b, const cDiem &c) const
{
    return (b.getX() - a.getX()) * (c.getY() - a.getY()) - (b.getY() - a.getY()) * (c.getX() - a.getX());
}

/*Đầu vào: Không có
Đầu ra: true nếu đa giác lồi, false nếu không
Chức năng: Kiểm tra xem đa giác có phải là đa giác lồi không*/
bool cDaGiac::LaDaGiacLoi() const
{
    bool pos = false, neg = false;  //Dùng để đánh dấu hướng rẽ của hình
                                    //Pos rẽ trái, neg rẽ phải
    for(int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        int k = (i + 2) % n;

        double tich = TichCoHuong(ds[i], ds[j], ds[k]);

        if(tich > EPS)
            pos = true;
        else if(tich < -EPS)
            neg = true;
    }

    if(!pos && !neg)
        return false; //Thẳng hàng
    if(pos && neg)
        return false;   //Lõm
    return true; //Lồi
}

/*Đầu vào: Không có
Đầu ra: true nếu đa giác đều, false nếu không
Chức năng: Kiểm tra xem đa giác có phải là đa giác đều không*/
bool cDaGiac::LaDaGiacDeu() const
{
    if (!LaDaGiacLoi()) return false;

    //Kiểm tra các cạnh có bằng nhau không
    double d0 = DoDai(ds[0], ds[1]);
    for(int i = 1; i < n; i++)
    {
        int j = (i + 1) % n;
        double d  = DoDai(ds[i], ds[j]);

        if(fabs(d - d0) > EPS)
            return false;
    }

    //Kiểm tra các góc có bằng nhau không
    double cos0 = CosGoc(ds[n - 1], ds[0], ds[1]);
    for(int i = 1; i < n; i++)
    {
        int j = (i - 1 + n) % n; //Trước
        int k = (i + 1) % n; //Sau
        double cos = CosGoc(ds[j], ds[i], ds[k]);
        if(fabs(cos - cos0) > EPS)
            return false;
    }
    return true;
}

/*Đầu vào: Không có
Đầu ra: Loại đa giác (0: không phải đa giác, 1: lồi, 2: lõm, 3: đều)
Chức năng: Phân loại đa giác*/
int cDaGiac::LoaiDaGiac() const
{
    if(fabs(DienTich()) < EPS)
        return 0; //Không phải đa giác (Thẳng hàng)
    if (!LaDaGiacLoi())
        return 2; //Lõm
    if (LaDaGiacDeu())
        return 3; //Đều
    return 1; //Lồi
}

/*Đầu vào: Không có
Đầu ra: Chu vi của đa giác
Chức năng: Tính chu vi của đa giác*/
double cDaGiac::ChuVi() const
{
    if(LoaiDaGiac() == 0)
        return 0;
    double cv = 0;
    for(int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        double x = ds[i].getX() - ds[j].getX();
        double y = ds[i].getY() - ds[j].getY();

        cv += sqrt(x * x + y * y);
    }
    return cv;
}

/*Đầu vào: Không có
Đầu ra: Diện tích của đa giác
Chức năng: Tính diện tích của đa giác*/
double cDaGiac::DienTich() const
{
    double s = 0;
    for(int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;

        s += ds[i].getX() * ds[j].getY()
           - ds[j].getX() * ds[i].getY();
    }
    return fabs(s) / 2;
}

/*Đầu vào: Độ tịnh tiến x, y
Đầu ra: Không có
Chức năng: Tịnh tiến đa giác*/
void cDaGiac::TinhTien(double x, double y)
{
    for (int i = 0; i < n; i++)
        ds[i].TinhTien(x, y);
}

/*Đầu vào: Góc quay
Đầu ra: Không có
Chức năng: Quay đa giác*/
void cDaGiac::Quay(double goc)
{
    for (int i = 0; i < n; i++)
        ds[i].Quay(goc);
}

/*Đầu vào: Hệ số thu phóng
Đầu ra: Không có
Chức năng: Thu phóng đa giác*/
void cDaGiac::ThuPhong(double k)
{
    for (int i = 0; i < n; i++)
        ds[i].ThuPhong(k);
}