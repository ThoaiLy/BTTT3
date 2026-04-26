#pragma once

class cArray{
    private:
        int n; //Số phần tử của mảng
        int *arr;
        bool LaSNT(int x) const;
        void Heapify(int n, int i);
        void Merge(int l, int m, int r);
    public:
        cArray();
        cArray(int size);
        cArray(const cArray& other);
        ~cArray();
        void TaoNgauNhien(int size);
        void Xuat() const;
        bool DemX(int x, int &cnt) const;
        bool KtTangDan() const;
        bool TimLeNhoNhat(int &minOdd) const;
        bool TimSNTLonNhat(int &SNTmax) const;
        void SelectionSort();
        void InsertionSort();
        void HeapSort();
        void QuickSort(int l, int r);
        void MergeSort(int l, int r);
};