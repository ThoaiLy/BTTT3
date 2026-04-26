#include <iostream>
#include "cDSNV.h"

using namespace std;

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Khởi tạo danh sách nhân viên sản xuất mặc định. Số lượng là 0
*/
cDSNV::cDSNV()
{
    n = 0;
    NhanVien = NULL;
}

/*Đầu vào: Số lượng nhân viên
Đầu ra: Không có
Chức năng: Khởi tạo danh sách nhân viên sản xuất mặc định với số lượng được cho
*/
cDSNV::cDSNV(int soluong)
{
    n = soluong;
    NhanVien = new cNhanVienSX[n];
}

/*Đầu vào: Danh sách nhân viên sản xuất
Đầu ra: Không có
Chức năng: Sao chép danh sách nhân viên sản xuất
*/
cDSNV::cDSNV(const cDSNV &other)
{
    n = other.n;
    NhanVien = new cNhanVienSX[n];
    for (int i = 0; i < n; i++)
    {
        NhanVien[i] = other.NhanVien[i];
    }
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Hủy danh sách nhân viên sản xuất
*/
cDSNV::~cDSNV()
{
    delete[] NhanVien;
    NhanVien = NULL;
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Nhập và kiểm tra thông tin danh sách nhân viên sản xuất
*/
void cDSNV::Nhap()
{
    cout << "Nhập số lượng nhân viên: ";
    while (true)
    {
        cin >> n;
        if (cin.fail() || cin.peek() != '\n' || n < 0)
        {
            cout << "Dữ liệu nhập sai. Vui lòng nhập lại.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        break;
    }
    cin.ignore();
    if (n == 0)
    {
        cout << "DANH SÁCH RỖNG!";
        return;
    }
    delete[] NhanVien;
    NhanVien = new cNhanVienSX[n];

    for(int i = 0; i < n; i++)
    {
        cout << "\nNhập thông tin nhân viên thứ " << i + 1 << "\n";
        NhanVien[i].Nhap();
    }
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Xuất thông tin danh sách nhân viên sản xuất
*/
void cDSNV::Xuat() const
{
    if(n == 0)
    {
        cout << "DANH SÁCH RỖNG!";
        return;
    }

    cout << "\n=======Danh sách nhân viên=======\n";
    for(int i = 0; i < n; i++)
    {
        cout << "-------------------------\n";
        cout << "Nhân viên thứ " << i + 1 << "\n";
        NhanVien[i].Xuat();
        cout << "\n-------------------------\n";
    }
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Tìm và xuất thông tin nhân viên có lương thấp nhất
*/
void cDSNV::NVLuongThapNhat() const
{
    if(n == 0) return;
    int LuongNN = NhanVien[0].Luong();
    for(int i = 1; i < n; i++)
    {
        int l = NhanVien[i].Luong();
        if(l < LuongNN)
            LuongNN = l;
    }

    cout << "\n___________________________________\n";
    cout << "\nCác nhân viên có lương nhỏ nhất là:\n";
    for(int i = 0; i < n; i++)
    {
        int l = NhanVien[i].Luong();
        if(l == LuongNN)
            cout << NhanVien[i].getHoTen() << '\n';
    }
    cout << "___________________________________\n";
}

/*Đầu vào: Không có
Đầu ra: Tổng lương
Chức năng: Tính tổng lương của tất cả nhân viên
*/
int cDSNV::TongLuong() const
{
    int sum = 0;
    for(int i = 0; i < n; i++)
    {
        int l = NhanVien[i].Luong();
        sum += l;
    }
    return sum;
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Tìm và xuất thông tin nhân viên lớn tuổi nhất
*/
void cDSNV::NVLonTuoiNhat() const
{
    if(n == 0) return;
    int Nam = NhanVien[0].getNam();
    int Thang = NhanVien[0].getThang();
    int Ngay = NhanVien[0].getNgay();
    for(int i = 1; i < n; i++)
    {
        int nam = NhanVien[i].getNam();
        int t = NhanVien[i].getThang();
        int ng = NhanVien[i].getNgay();
        if(nam < Nam)
        {
            Nam = nam;
            Thang = t;
            Ngay = ng;
        }
        else if (nam == Nam)
        {
            if(t == Thang)
            {
                if(ng < Ngay)
                {
                    Nam = nam;
                    Thang = t;
                    Ngay = ng;
                }
            }
            else if(t < Thang)
            {
                Nam = nam;
                Thang = t;
                Ngay = ng;
            }

        }
    }

    cout << "\n___________________________________\n";
    cout << "\nCác nhân viên lớn tuổi nhất là:\n";
    for(int i = 0; i < n; i++)
    {
        int nam = NhanVien[i].getNam();
        int t = NhanVien[i].getThang();
        int ng = NhanVien[i].getNgay();
        if(nam == Nam && t == Thang && ng == Ngay)
            cout << NhanVien[i].getHoTen() << '\n';
    }
    cout << "___________________________________\n";
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Sắp xếp danh sách nhân viên tăng dần theo lương
*/
void cDSNV::SapXep()
{
    for(int i = 0; i < n - 1; i++)
    {
        int min = i;
        for(int j = i + 1; j < n; j++)
            if(NhanVien[j].Luong() < NhanVien[min].Luong())
                min = j;
        swap(NhanVien[i], NhanVien[min]);
    }
}