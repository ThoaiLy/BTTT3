#include <iostream>
#include <cmath>
#include "cDiem.h"
#define Pi 3.141592653589793
#define EPS 1e-4

using namespace std;

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Khởi tạo một điểm với tọa độ (0, 0)*/
cDiem::cDiem()
{
    dx = dy = 0;
}

/*Đầu vào: Hai số thực x, y
Đầu ra: Không có
Chức năng: Khởi tạo một điểm với tọa độ (x, y)*/
cDiem::cDiem(double x, double y)
{
    dx = x;
    dy = y;
}

/*Đầu vào: Một đối tượng cDiem lưu tọa độ
Đầu ra: Không có
Chức năng: Sao chép tọa độ*/
cDiem::cDiem(const cDiem &other)
{
    dx = other.dx;
    dy = other.dy;
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Nhập và kiểm tra tọa độ nhập vào*/
void cDiem::Nhap()
{
    cout << "Nhập tọa độ x, y: ";
    while(true)
    {
        cin >> dx >> dy;
        if(cin.fail() || cin.peek() != '\n') //Kiểm tra dữ liệu nhâp vào có hợp lệ không
        {
            cout << "Dữ liệu nhập sai. Vui lòng nhập lại: ";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        break;
    }
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Xuất tọa độ*/
void cDiem::Xuat() const
{
    cout << "(" << (fabs(dx) < EPS ? 0 : dx) << ", " << (fabs(dy) < EPS ? 0 : dy) << ")\n"; // Chuẩn hóa lại số
}

/*Đầu vào: Không có
Đầu ra: Giá trị tọa độ x
Chức năng: Trả về tọa độ x*/
double cDiem::getX() const
{
    return dx;
}

/*Đầu vào: Không có
Đầu ra: Giá trị tọa độ y
Chức năng: Trả về tọa độ y*/
double cDiem::getY() const
{
    return dy;
}

/*Đầu vào: Tọa độ x mới
Đầu ra: Không có
Chức năng: Gán tọa độ x*/
void cDiem::setX(double x)
{
    dx = x;
}
/*Đầu vào: Tọa độ y mới
Đầu ra: Không có
Chức năng: Gán tọa độ y*/
void cDiem::setY(double y)
{
    dy = y;
}

/*Đầu vào: Độ tịnh tiến x, y
Đầu ra: Không có
Chức năng: Tịnh tiến điểm*/
void cDiem::TinhTien(double x, double y)
{
    dx += x;
    dy += y;
}

/*Đầu vào: Góc quay
Đầu ra: Không có
Chức năng: Quay điểm*/
void cDiem::Quay(double goc)
{
    double x = dx, y = dy;
    
    double rad = goc * Pi / 180.0; //Đổi sang radian

    dx = x * cos(rad) - y * sin(rad);
    dy = x * sin(rad) + y * cos(rad);

    dx = (fabs(dx) < EPS) ? 0 : dx; // Chuẩn hóa lại số
    dy = (fabs(dy) < EPS) ? 0 : dy; // Chuẩn hóa lại số
}

/*Đầu vào: Hệ số thu phóng
Đầu ra: Không có
Chức năng: Thu phóng điểm*/
void cDiem::ThuPhong(double k)
{
    dx *= k;
    dy *= k;
    dx = (fabs(dx) < EPS) ? 0 : dx; // Chuẩn hóa lại số
    dy = (fabs(dy) < EPS) ? 0 : dy; // Chuẩn hóa lại số
}