#include <iostream>
#include <string>
#include "cNhanVienSX.h"

using namespace std;

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Khởi tạo nhân viên sản xuất với các giá trị mặc định
*/
cNhanVienSX::cNhanVienSX()
{
    MaNV = "";
    HoTen = "";
    Ngay = 1;
    Thang = 1;
    Nam = 2000;
    SanLuong = 0;
    Gia = 0;
}

/*Đầu vào: Các thông tin của nhân viên sản xuất
Đầu ra: Không có
Chức năng: Khởi tạo nhân viên sản xuất với các giá trị đã cho
*/
cNhanVienSX::cNhanVienSX(std::string ma, std::string ten, int ngay, int thang, int nam, int sl, int gia)
{
    MaNV = ma;
    HoTen = ten;
    Ngay = ngay;
    Thang = thang;
    Nam = nam;
    SanLuong = sl;
    Gia = gia;
}

/*Đầu vào: Đối tượng chứa thông tin nhân viên sản xuất
Đầu ra: Không có
Chức năng: Sao chép thông tin nhân viên sản xuất
*/
cNhanVienSX::cNhanVienSX(const cNhanVienSX &other)
{
    MaNV = other.MaNV;
    HoTen = other.HoTen;
    Ngay = other.Ngay;
    Thang = other.Thang;
    Nam = other.Nam;
    SanLuong = other.SanLuong;
    Gia = other.Gia;
}

/*Đầu vào: Mã nhân viên
Đầu ra: true nếu mã hợp lệ, false nếu không hợp lệ
Chức năng: Kiểm tra tính hợp lệ của mã nhân viên
*/
bool cNhanVienSX::CheckMaNV(const std::string &ma) const
{
    if (ma.length() != 8)
        return false;

    for (int i = 0; i < (int)ma.length(); i++)
    {
        if (!isdigit((unsigned char)ma[i]))
            return false;
    }

    return true;
}

/*Đầu vào: Tên nhân viên
Đầu ra: true nếu tên hợp lệ, false nếu không hợp lệ
Chức năng: Kiểm tra tính hợp lệ của tên nhân viên
*/
bool cNhanVienSX::CheckHoTen(const std::string &name) const
{
    if (name.length() == 0)
        return false;

    bool allSpace = true;

    for (int i = 0; i < (int)name.length(); i++)
    {
        char c = name[i];

        if (!isalpha(c) && c != ' ')
            return false;

        if (c != ' ')
            allSpace = false;
    }

    if (allSpace)
        return false;

    return true;
}

/*Đầu vào: Ngày sinh
Đầu ra: true nếu ngày sinh hợp lệ, false nếu không hợp lệ
Chức năng: Kiểm tra tính hợp lệ của ngày sinh
*/
bool cNhanVienSX::CheckNgay(int d, int m, int y) const
{
    if (d <= 0 || m <= 0 || m > 12 || y < 1800 || y > 2100 ) //Năm nhập chỉ giới hạn trong khoảng [1800 - 2100]
            return false;
    if (m == 2)
    {
        if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0)
        {
            if (d > 29)
                return false;
        }
        else
        {
            if (d > 28)
                return false;
        }
    }
    else if (m == 1 || m == 3 || m == 5 || m == 7 || m == 8 || m == 10 || m == 12)
    {
        if (d > 31)
            return false;
    }
    else
    {
        if (d > 30)
            return false;
    }
    return true;
}

/*Đầu vào: Thông báo yêu cầu người dùng nhập, bool duong để đánh dấu có bắt buộc nhập số dương hay không
Đầu ra: Số nguyên đã nhập
Chức năng: Nhập và kiểm tra dữ liệu*/
int cNhanVienSX::NhapGT(std::string thongBao, bool duong)
{
    int num;
    while (true)
    {
        cout << thongBao;
        cin >> num;

        //duong = false: có thể nhập số âm hoặc dương
        //duong = true: chỉ được nhập số dương
        if (cin.fail() || cin.peek() != '\n' || (duong && num <= 0))
        {
            cout << "Dữ liệu nhập sai. Vui lòng nhập lại.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        break;
    }
    cin.ignore();
    return num;
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Nhập thông tin nhân viên sản xuất
*/
void cNhanVienSX::Nhap()
{
    cout << "Nhập mã nhân viên(8 chữ số): ";
    while (true)
    {
        getline(cin, MaNV);
        if (!CheckMaNV(MaNV))
        {
            cout << "Mã nhân viên không hợp lệ. Vui lòng nhập lại mã nhân viên(8 chữ số): ";
            continue;
        }
        break;
    }

    cout << "Nhập họ tên: ";
    while (true)
    {
        getline(cin, HoTen);
        if (!CheckHoTen(HoTen))
        {
            cout << "Họ tên không hợp lệ. Vui lòng nhập lại: ";
            continue;
        }
        break;
    }
    
    cout << "Nhập ngày tháng năm sinh (Cách nhau bởi dấu cách): ";
    while (true)
    {
        cin >> Ngay >> Thang >> Nam;
        if (!cin.fail() && cin.peek() == '\n' && CheckNgay(Ngay, Thang, Nam))
            break;

        cout << "Ngày sinh không hợp lệ. Vui lòng nhập lại: ";
        cin.clear();
        cin.ignore(10000, '\n');
    }

    SanLuong = NhapGT("Nhập số lượng sản phẩm đã gia công: ", true);
    Gia = NhapGT("Nhập đơn giá một sản phẩm(VNĐ): ", true);
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Xuất thông tin nhân viên sản xuất
*/
void cNhanVienSX::Xuat() const
{
    cout << "Mã nhân viên: " << MaNV;
    cout << "\nHọ tên: " << HoTen;
    cout << "\nNgày tháng năm sinh: " << Ngay << "/" << Thang << "/" << Nam;
    cout << "\nSố lượng sản phẩm đã gia công: " << SanLuong;
    cout << "\nĐơn giá một sản phẩm: " << Gia;
}

/*Đầu vào: Không có
Đầu ra: Mã nhân viên
Chức năng: Lấy mã nhân viên
*/
string cNhanVienSX::getMaNv() const
{
    return MaNV;
}

/*Đầu vào: Không có
Đầu ra: Họ tên
Chức năng: Lấy họ tên
*/
string cNhanVienSX::getHoTen() const
{
    return HoTen;
}

/*Đầu vào: Không có
Đầu ra: Ngày sinh
Chức năng: Lấy ngày sinh
*/
int cNhanVienSX::getNgay() const
{
    return Ngay;
}

/*Đầu vào: Không có
Đầu ra: Tháng sinh
Chức năng: Lấy tháng sinh
*/
int cNhanVienSX::getThang() const
{
    return Thang;
}

/*Đầu vào: Không có
Đầu ra: Năm sinh
Chức năng: Lấy năm sinh
*/
int cNhanVienSX::getNam() const
{
    return Nam;
}

/*Đầu vào: Không có
Đầu ra: Số lượng sản phẩm đã gia công
Chức năng: Lấy số lượng sản phẩm đã gia công
*/
int cNhanVienSX::getSanLuong() const
{
    return SanLuong;
}

/*Đầu vào: Không có
Đầu ra: Đơn giá một sản phẩm
Chức năng: Lấy đơn giá một sản phẩm
*/
int cNhanVienSX::getGia() const
{
    return Gia;
}

/*Đầu vào: Mã nhân viên
Đầu ra: Không có
Chức năng: Thiết lập mã nhân viên
*/
void cNhanVienSX::setMaNv(string ma)
{
    if(CheckMaNV(ma))
        MaNV = ma;
}

/*Đầu vào: Họ tên
Đầu ra: Không có
Chức năng: Thiết lập họ tên
*/
void cNhanVienSX::setHoTen(string ten)
{
    if(CheckHoTen(ten))
        HoTen = ten;
}

/*Đầu vào: Ngày sinh
Đầu ra: Không có
Chức năng: Thiết lập ngày sinh
*/
void cNhanVienSX::setNgay(int ngay)
{
    if(CheckNgay(ngay, Thang, Nam))
        Ngay = ngay;
}

/*Đầu vào: Tháng sinh
Đầu ra: Không có
Chức năng: Thiết lập tháng sinh
*/
void cNhanVienSX::setThang(int thang)
{
    if(CheckNgay(Ngay, thang, Nam))
        Thang = thang;
}

/*Đầu vào: Năm sinh
Đầu ra: Không có
Chức năng: Thiết lập năm sinh
*/
void cNhanVienSX::setNam(int nam)
{
    if(CheckNgay(Ngay, Thang, nam))
        Nam = nam;
}

/*Đầu vào: Số lượng sản phẩm đã gia công
Đầu ra: Không có
Chức năng: Thiết lập số lượng sản phẩm đã gia công
*/
void cNhanVienSX::setSanLuong(int sl)
{
    if(sl >= 0)
        SanLuong = sl;
}

/*Đầu vào: Đơn giá một sản phẩm
Đầu ra: Không có
Chức năng: Thiết lập đơn giá một sản phẩm
*/
void cNhanVienSX::setGia(int gia)
{
    if(gia >= 0)
        Gia = gia;
}

/*Đầu vào: Không có
Đầu ra: Lương
Chức năng: Tính lương
*/
int cNhanVienSX::Luong() const
{
    return (SanLuong * Gia);
}