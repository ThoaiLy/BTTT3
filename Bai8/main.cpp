#include <iostream>
#include <Windows.h>
#include "cNhanVienSX.h"
#include "cDSNV.h"

using namespace std;

int main()
{
    SetConsoleOutputCP(65001);
    cDSNV list;

    list.Nhap();
    list.Xuat();
    list.NVLuongThapNhat();
    cout << "\nTổng lương công ty phải trả cho nhân viên là: " << list.TongLuong();
    list.NVLonTuoiNhat();

    cout << "\nDanh sách nhân viên sau khi sắp xếp theo lương là: ";
    list.SapXep();
    list.Xuat();

    return 0;
}