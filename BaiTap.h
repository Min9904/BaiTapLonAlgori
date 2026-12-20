#pragma once

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <numeric>
#include <functional>

using namespace std;


// Ket qua 1D: tong lon nhat va vi tri doan con a[j..k], danh so tu 1
struct KetQua {
    long long tong;
    int j;
    int k;
};

// Ket qua 2D: tong lon nhat va hinh chu nhat tu goc (h1, c1) den goc (h2, c2), danh so tu 1
struct KetQua2D {
    long long tong;
    int h1;
    int c1;
    int h2;
    int c2;
};


// Bo dem phep toan co ban (cong / so sanh), dinh nghia trong main.cpp
extern long long soPhepToan;


// Cac giai thuat 1D (moi giai thuat mot file .cpp)
KetQua vetCan(const vector<long long>& a);
KetQua vetCanTienTo(const vector<long long>& a);
KetQua chiaDeTri(const vector<long long>& a);
KetQua quyHoachDong(const vector<long long>& a);

// Cac giai thuat 2D
KetQua2D vetCan2D(const vector<vector<long long>>& maTran);
KetQua2D quyHoachDong2D(const vector<vector<long long>>& maTran);


// Kiem thu tinh dung (KiemThu.cpp): lua chon 1, 2, 5
void kiemTraNho();
void kiemThuNgauNhien();
void thuDuLieuMoi();


// Sinh va doc bo test (DuLieu.cpp): lua chon 3
extern vector<int> KICH_THUOC_1D;
extern vector<int> KICH_THUOC_2D;
extern vector<string> LOAI_DU_LIEU;
extern int SO_BO;

string tenFile1D(int n, string loai, int bo);
string tenFile2D(int n, string loai, int bo);

void sinhBoTest();
vector<long long> docMang(string tenFile);
vector<vector<long long>> docMaTran(string tenFile);


// Do thoi gian va so phep toan, ghi CSV (DoDac.cpp): lua chon 4
void doDac();
