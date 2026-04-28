#include <iostream>
#include <Windows.h>
#include "cDaThuc.h"

using namespace std;

/*Đầu vào: Thông báo yêu cầu người dùng nhập, bool duong để đánh dấu có bắt buộc nhập số dương hay không
Đầu ra: Số nguyên đã nhập
Chức năng: Nhập và kiểm tra dữ liệu*/
double Nhap(string thongBao, bool duong = false)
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
            cout << "Dữ liệu nhập sai!\n";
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

    cDaThuc A, B;

    cout << "Nhập đa thức A\n";
    A.Nhap();
    cout << "A(x) = "; A.Xuat();
    cout << "\nNhập đa thức B\n";
    B.Nhap();
    cout << "B(x) = "; B.Xuat();

    //Tính giá trị của đa thức tại x
    double x = Nhap("\nNhập giá trị x: ");
    cout << "Giá trị của đa thức A với x = " << x << " là: " << A.TinhGiaTri(x) << '\n';
    cout << "Giá trị của đa thức B với x = " << x << " là: " << B.TinhGiaTri(x) << '\n';

    //Tính tổng và hiệu của 2 đa thức
    cout << "\nTổng 2 đa thức A và B là: "; A.Cong(B).Xuat();
    cout << "Hiệu 2 đa thức A và B là: "; A.Tru(B).Xuat();

    return 0;
}