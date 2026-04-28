#include <iostream>
#include <climits>
#include<ctime>
#include "cArray.h"

using namespace std;

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Khởi tạo mảng rỗng, số phần tử bằng 0*/
cArray::cArray()
{
    n = 0;
    arr = NULL;
}

/*Đầu vào: size: kích thước mảng
Đầu ra: Không có
Chức năng: Khởi tạo mảng với size phần tử, giá trị ban đầu là 0*/
cArray::cArray(int size)
{
    if(size > 0)
    {
        n = size;
        arr = new int[n];
        for(int i = 0; i < n; i++)
            arr[i] = 0;
    }
    else
    {
        n = 0;
        arr = NULL;
    }
}

/*Đầu vào: other: đối tượng mảng cần sao chép
Đầu ra: Không có
Chức năng: Sao chép mảng từ đối tượng other*/
cArray::cArray(const cArray& other)
{
    n = other.n;
    if(n > 0)
    {
        arr = new int[n];
        for(int i = 0; i < n; i++)
            arr[i] = other.arr[i];
    }
    else
        arr = NULL;
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Giải phóng bộ nhớ đã cấp phát cho mảng*/
cArray::~cArray()
{
    delete[] arr;
    arr = NULL;
}

/*Đầu vào: size: kích thước mảng
Đầu ra: Không có
Chức năng: Tạo mảng ngẫu nhiên với size phần tử*/
void cArray::TaoNgauNhien(int size)
{
    delete[] arr;    
    n = size;
    arr = new int[n];

    for(int i = 0; i < n; i++)
        arr[i] = rand() % 1001 - 500; //Tạo giá trị ngẫu nhiên trong khỏng [-500, 500]
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Xuất các phần tử của mảng*/
void cArray::Xuat() const
{
    if(n == 0)
    {
        cout << "Mảng rỗng\n";
        return;
    }

    for(int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << '\n';
}

/*Đầu vào: x: giá trị cần đếm, cnt: biến lưu số lần xuất hiện
Đầu ra: true nếu thành công, false nếu không thành công (Trường hợp mảng rỗng)
Chức năng: Đếm số lần xuất hiện của giá trị x trong mảng*/
bool cArray::DemX(int x, int &cnt) const
{
    if(n == 0)
        return false;

    cnt = 0;
    for(int i = 0; i < n; i++)
        if(arr[i] == x)
            cnt++;
    return true;;
}

/*Đầu vào: Không có
Đầu ra: true nếu mảng tăng dần, false nếu không
Chức năng: Kiểm tra xem mảng có tăng dần không*/
bool cArray::KtTangDan() const
{
    for(int i = 0; i < n - 1; i++)
        if(arr[i] > arr[i + 1])
            return false;
    return true;
}

/*Đầu vào: Không có
Đầu ra: true nếu tìm thấy, false nếu không tìm thấy
Chức năng: Tìm số lẻ nhỏ nhất trong mảng*/
bool cArray::TimLeNhoNhat(int &minOdd) const
{
    if(n == 0)
        return false;

    bool found = false;
    minOdd = INT_MAX;
    for(int i = 0; i < n; i++)
    {
        if(arr[i] % 2 != 0 && arr[i] < minOdd)
        {
            found = true;
            minOdd = arr[i];
        }
    }

    return found;
}

/*Đầu vào: x: giá trị cần kiểm tra
Đầu ra: true nếu là số nguyên tố, false nếu không
Chức năng: Kiểm tra số có phải là số nguyên tố không*/
bool cArray::LaSNT(int x) const
{
    if(x < 2)
        return false;
    for(int i = 2; i * i <= x; i++)
        if(x % i == 0)
            return false;
    return true;
}

/*Đầu vào: Không có
Đầu ra: true nếu tìm thấy, false nếu không tìm thấy
Chức năng: Tìm số nguyên tố lớn nhất trong mảng*/
bool cArray::TimSNTLonNhat(int &SNTmax) const
{
    if(n == 0)
        return false;

    SNTmax = -1;
    bool found = false;
    for(int i = 0; i < n; i++)
    {
        if(LaSNT(arr[i]) && arr[i] > SNTmax)
        {
            found = true;
            SNTmax = arr[i];
        }
    }
    
    return found;
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Sắp xếp mảng theo thứ tự tăng dần*/
void cArray::SelectionSort()
{
    for(int i = 0; i < n - 1; i++)
    {
        int min = i;
        for(int j = i + 1; j < n; j++)
        {
            if(arr[j] < arr[min])
                min = j;
        }
        swap(arr[i], arr[min]);
    }
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Sắp xếp mảng theo thứ tự tăng dần*/
void cArray::InsertionSort()
{
    int pos;
    for(int i = 1; i < n; i++)
    {
        int x = arr[i];
        pos = i - 1;
        while(pos >= 0 && x < arr[pos])
        {
            arr[pos + 1] = arr[pos];
            pos--;
        }
        arr[pos + 1] = x;
    }
}

/*Đầu vào: Kích thước mảng và chỉ số phần tử cần heapify
Đầu ra: Không có
Chức năng: Heapify một phần tử trong mảng*/
void cArray::Heapify(int n, int i)
{
    int l = 2*i + 1;
    int r = 2*i + 2;

    int largest = i;
    if(l < n && arr[l] > arr[largest])
        largest = l;
    if(r < n && arr[r] > arr[largest])
        largest = r;
    if(largest != i){
        swap(arr[i], arr[largest]);
        Heapify(n, largest);
    }
}

/*Đầu vào: Không có
Đầu ra: Không có
Chức năng: Sắp xếp mảng theo thứ tự tăng dần*/
void cArray::HeapSort()
{
    //Build heap
    for(int i = n / 2 - 1; i >= 0; i--)
        Heapify(n, i);
    
    for(int i = n - 1; i > 0; i--)
    {
        swap(arr[0], arr[i]);
        Heapify(i, 0);
    }
}

/*Đầu vào: Chỉ số bắt đầu và kết thúc của mảng
Đầu ra: Không có
Chức năng: Sắp xếp mảng theo thứ tự tăng dần*/
void cArray::QuickSort(int l, int r)
{
    if(l >= r)
        return;
    int i = l, j = r, pivot = arr[(l + r) / 2];
    while(i < j)
    {
        while(arr[i] < pivot) i++;
        while(arr[j] > pivot) j--;

        if(i <= j)
        {
            swap(arr[i], arr[j]);
            i++;
            j--;
        }
    }
    QuickSort(l, j);
    QuickSort(i, r);
}

/*Đầu vào: Chỉ số bắt đầu, giữa và kết thúc của mảng
Đầu ra: Không có
Chức năng: Trộn hai nửa của mảng đã sắp xếp*/
void cArray::Merge(int l, int m, int r)
{
    int *L, *R;
    int n1 = m - l + 1;
    int n2 = r - m;
    L = new int[n1];
    R = new int[n2];

    for(int i = 0; i < n1; i++)
        L[i] = arr[l + i];

    for(int i = 0; i < n2; i++)
        R[i] = arr[m + 1 + i];
    
    int i = 0, j = 0;
    while(i < n1 && j < n2)
    {
        if(L[i] < R[j])
            arr[l++] = L[i++];
        else
            arr[l++] = R[j++];
    }
    while(i < n1)
        arr[l++] = L[i++];
    while(j < n2)
        arr[l++] = R[j++];
    delete[] L;
    delete[] R;
}

/*Đầu vào: Chỉ số bắt đầu và kết thúc của mảng
Đầu ra: Không có
Chức năng: Sắp xếp mảng theo thứ tự tăng dần*/
void cArray::MergeSort(int l, int r)
{
    if(l >= r) return;
    int m = (l + r) / 2;
    MergeSort(l, m);
    MergeSort(m + 1, r);
    Merge(l, m, r);
}