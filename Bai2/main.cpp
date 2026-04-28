#include <iostream>
#include <Windows.h>
#include "cDaGiac.h"

using namespace std;

double Nhap(string thongBao, bool duong = false)
{
    double num;
    while(true)
    {
        cout << thongBao;
        cin >> num;
        if(cin.fail() ||  cin.peek() != '\n' || (duong && num <= 0))
        {
            cout << "Dữ liệu nhập sai!";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        return num;
    }
}

int main()
{
    SetConsoleOutputCP(65001);
    
    cDaGiac a;
    a.Nhap();
    cout << "\nCác đỉnh đa giác vừa nhập là:\n";
    a.Xuat();

    //Loại đa giác
    int loai = a.LoaiDaGiac();

    cout << "\n===== PHÂN LOẠI =====\n";
    if (loai == 0)
        cout << "Không phải đa giác (các điểm thẳng hàng)\n";
    else if (loai == 1)
        cout << "Đa giác lồi\n";
    else if (loai == 2)
        cout << "Đa giác lõm\n";
    else if (loai == 3)
        cout << "Đa giác đều\n";

    //Chu vi và diện tích
    cout << "\nChu vi đa giác: " << a.ChuVi() << '\n';
    cout << "Diện tích đa giác: " << a.DienTich() << '\n';

    //Tịnh tiến
    double dx = Nhap("\nNhập x để tịnh tiến: ");
    double dy = Nhap("Nhập y để tịnh tiến: ");
    a.TinhTien(dx, dy);
    cout << "Sau khi tịnh tiến:\n";
    a.Xuat();

    //Quay
    double goc = Nhap("\nNhập góc quay(Theo độ): ");
    a.Quay(goc);
    cout << "Sau khi quay:\n";
    a.Xuat();

    //Thu phóng
    double k = Nhap("\nNhập k để thu phóng(k > 1: Phóng to; 0 < k < 1: Thu nhỏ): ", true);
    a.ThuPhong(k);
    if(k > 1)
    {
        cout << "Sau khi phóng to là:\n";
        a.Xuat();
    }
    else if(k < 1)
    {
        cout << "Sau khi thu nhỏ là:\n";
        a.Xuat();
    }
    else
    {
        cout << "Không thay đổi hình:\n";
        a.Xuat();
    }

    return 0;
}