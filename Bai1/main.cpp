#include <iostream>
#include <string>
#include <Windows.h>
#include "cTamGiac.h"

using namespace std;

/*Đầu vào: Thông báo yêu cầu người dùng nhập, bool duong để đánh dấu có bắt buộc nhập số dương hay không
Đầu ra: Số nguyên đã nhập
Chức năng: Nhập và kiểm tra dữ liệu*/
double NhapGT(string thongBao, bool duong = false)
{
    double num;
    while(true)
    {
        cout << thongBao;
        cin >> num;

        //duong = false: có thể nhập số âm hoặc dương
        //duong = true: chỉ được nhập số dương
        if(cin.fail() || cin.peek() != '\n' || (duong && num <= 0))
        {
            cout << "Dữ liệu không hợp lệ!\n";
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
    cTamGiac tg;

    cout << "=== NHẬP TAM GIÁC ===\n";
    tg.Nhap();

    cout << "\n=== TỌA ĐỘ BAN ĐẦU ===\n";
    tg.Xuat();

    // Loại tam giác
    cout << "\n=== LOẠI TAM GIÁC ===\n";
    int loai = tg.LoaiTamGiac();
    
    if (loai == -1)
        cout << "Không phải tam giác\n";
    else if (loai == 4)
        cout << "Tam giác đều\n";
    else if (loai == 3)
        cout << "Tam giác vuông cân\n";
    else if (loai == 2)
        cout << "Tam giác vuông\n";
    else if (loai == 1)
        cout << "Tam giác cân\n";
    else
        cout << "Tam giác thường\n";

    // Chu vi + diện tích
    cout << "\nChu vi: " << tg.ChuVi() << endl;
    cout << "Diện tích: " << tg.DienTich() << endl;

    //Tịnh tiến
    double dx = NhapGT("\nNhập x để tịnh tiến: ");
    double dy = NhapGT("Nhập y để tịnh tiến: ");
    tg.TinhTien(dx, dy);

    cout << "Sau khi tịnh tiến:\n";
    tg.Xuat();

    //Quay
    double goc = NhapGT("\nNhập góc quay (độ): ");
    tg.Quay(goc);

    cout << "Sau khi quay:\n";
    tg.Xuat();

    //Thu phóng
    double k = NhapGT("\nNhập k để thu phóng(k > 1: Phóng to; 0 < k < 1: Thu nhỏ): ", true);
    tg.ThuPhong(k);
    if(k > 1)
    {
        cout << "Sau khi phóng to là:\n";
        tg.Xuat();
    }
    else if(k < 1)
    {
        cout << "Sau khi thu nhỏ là:\n";
        tg.Xuat();
    }
    else
    {
        cout << "Không thay đổi hình\n";
        tg.Xuat();
    }

    return 0;
}