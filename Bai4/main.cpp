#include <iostream>
#include <ctime>
#include <Windows.h>
#include "cArray.h"

using namespace std;

/*Đầu vào: Thông báo yêu cầu người dùng nhập, bool duong để đánh dấu có bắt buộc nhập số dương hay không
Đầu ra: Số nguyên đã nhập
Chức năng: Nhập và kiểm tra dữ liệu*/
int Nhap(string thongBao, bool duong = false)
{
    int num;
    while(true)
    {
        cout << thongBao;
        cin >> num;

        //duong = false: có thể nhập số âm hoặc dương
        //duong = true: chỉ được nhập số dương
        if(cin.fail() || cin.peek() != '\n' || (duong && num < 0))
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
    srand(time(0));

    cArray a;
    //Tạo mảng n số ngẫu nhiên
    int n = Nhap("Nhập n: ", true);
    a.TaoNgauNhien(n);
    cout << "Mảng vừa tạo là: ";
    a.Xuat();

    // Đếm số lần xuất hiện
    int x = Nhap("\nNhập x: ");
    int cnt;
    if(a.DemX(x, cnt))
        cout << "Số lần xuất hiện của " << x << " là: " << cnt << endl;
    else
        cout << "Mảng rỗng!\n";

    // Kiểm tra tăng dần
    if(a.KtTangDan())
        cout << "\nMảng tăng dần\n";
    else
        cout << "\nMảng không tăng dần\n";

    // Tìm số lẻ nhỏ nhất
    int minOdd;
    if(a.TimLeNhoNhat(minOdd))
        cout << "\nSố lẻ nhỏ nhất là: " << minOdd << endl;
    else
        cout << "\nMảng không có số lẻ\n";

    // Tìm số nguyên tố lớn nhất
    int maxPrime;
    if(a.TimSNTLonNhat(maxPrime))
        cout << "Số nguyên tố lớn nhất là: " << maxPrime << endl;
    else
        cout << "Mảng không có số nguyên tố\n";

    // Sắp xếp tăng dần
    cout << "\nMảng sau khi sắp xếp tăng là: ";
    a.QuickSort(0, n - 1);
    a.Xuat();

    return 0;
}