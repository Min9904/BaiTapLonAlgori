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


struct KetQua {
    long long tong;
    int j;
    int k;
};

struct KetQua2D {
    long long tong;
    int h1;
    int c1;
    int h2;
    int c2;
};


extern long long soPhepToan;


KetQua vetCan(const vector<long long>& a);
KetQua vetCanTienTo(const vector<long long>& a);
KetQua chiaDeTri(const vector<long long>& a);
KetQua quyHoachDong(const vector<long long>& a);

KetQua2D vetCan2D(const vector<vector<long long>>& maTran);
KetQua2D quyHoachDong2D(const vector<vector<long long>>& maTran);


void kiemTraNho();
void kiemThuNgauNhien();
void thuDuLieuMoi();


extern vector<int> KICH_THUOC_1D;
extern vector<int> KICH_THUOC_2D;
extern vector<string> LOAI_DU_LIEU;
extern int SO_BO;

string tenFile1D(int n, string loai, int bo);
string tenFile2D(int n, string loai, int bo);

void sinhBoTest();
vector<long long> docMang(string tenFile);
vector<vector<long long>> docMaTran(string tenFile);


void doDac();
