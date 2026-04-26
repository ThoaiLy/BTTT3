#include <iostream>
#include <cmath>
#include "cDaThuc.h"

using namespace std;

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Khởi tạo đa thức bậc 0 với hệ số 0
*/
cDaThuc::cDaThuc()
{
    n = 0;
    heso = new double[n + 1]{0};
}

/*Đầu vào: Bậc của đa thức
Đầu ra: Không có
Chức năng: Khởi tạo đa thức 0 với bậc cho trước
*/
cDaThuc::cDaThuc(int b)
{
    n = b;
    heso = new double[n + 1]{0};
}

/*Đầu vào: Đa thức khác
Đầu ra: Không có
Chức năng: Sao chép đa thức
*/
cDaThuc::cDaThuc(const cDaThuc &other)
{
    n = other.n;
    heso = new double[n + 1];
    for(int i = 0; i <= n; i++)
        heso[i] = other.heso[i];
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Giải phóng bộ nhớ
*/
cDaThuc::~cDaThuc()
{
    delete[] heso;
    heso = NULL;
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Nhập hệ số của đa thức và kiểm tra dữ liệu
*/
void cDaThuc::Nhap()
{
    cout << "Nhập bậc của đa thức(n >= 0): ";
    while(true)
    {
        cin >> n;
        if(cin.fail() || cin.peek() != '\n' || n < 0)
        {
            cout << "Dữ liệu nhập sai. Vui lòng nhập lại bậc đa thức: ";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        break;
    }

    delete[] heso;
    heso = new double[n + 1];
    for(int i = n; i >= 0; i--)
    {
        cout << "Nhập hệ số thứ của x^" << i << ": ";
        while (true)
        {
            cin >> heso[i];
            if(cin.fail() || cin.peek() != '\n')
            {
                cout << "Dữ liệu nhập sai. Vui lòng nhập lại hệ số: ";
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            break;
        }
        
    }
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Xuất đa thức
*/
void cDaThuc::Xuat() const
{
    bool empty = true;
    for(int i = n; i >= 0; i--)
    {
        if(heso[i] == 0)
            continue;
        if(!empty && heso[i] > 0)
            cout << "+";
        empty = false;
        
        if(i == 0)
            cout << heso[i];
        else if(i == 1)
        {
            if(heso[i] == 1)
                cout << "x";
            else if(heso[i] == -1)
                cout << "-x";
            else
                cout << heso[i] << "x";
        }
        else
        {
            if(heso[i] == 1)
                cout << "x^" << i;
            else if(heso[i] == -1)
                cout << "-x^" << i;
            else
                cout << heso[i] << "x^" << i;
        }
    }
    if(empty)
        cout << 0;
    cout << '\n';
}

/*Đầu vào: Giá trị của biến x
Đầu ra: Giá trị của đa thức tại x
Chức năng: Tính giá trị của đa thức tại x
*/
double cDaThuc::TinhGiaTri(int x) const
{
    double ans = 0;
    for(int i = 0; i <= n; i++)
        ans += heso[i] * pow(x, i);
    return ans;
}

/*Đầu vào: Đa thức khác
Đầu ra: Tổng của 2 đa thức
Chức năng: Cộng hai đa thức
*/
cDaThuc cDaThuc::Cong(const cDaThuc &other) const
{
    int nMax = max(n, other.n);
    cDaThuc res(nMax);
    for(int i = 0; i <= nMax; i++)
    {
        double hs1 = (i <= n) ? heso[i] : 0;
        double hs2 = (i <= other.n) ? other.heso[i] : 0;
        res.heso[i] = hs1 + hs2;
    }
    return res;
}

/*Đầu vào: Đa thức khác
Đầu ra: Hiệu của 2 đa thức
Chức năng: Trừ hai đa thức
*/
cDaThuc cDaThuc::Tru(const cDaThuc &other) const
{
    int nMax = max(n, other.n);
    cDaThuc res(nMax);
    for(int i = 0; i <= nMax; i++)
    {
        double hs1 = (i <= n) ? heso[i] : 0;
        double hs2 = (i <= other.n) ? other.heso[i] : 0;
        res.heso[i] = hs1 - hs2;
    }
    return res;
}