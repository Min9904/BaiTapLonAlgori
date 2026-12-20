#include "BaiTap.h"

// 18 muc kich thuoc 1D, tu 10 den 10^6
vector<int> KICH_THUOC_1D = { 10, 20, 50, 100, 200, 300, 500, 700, 1000,
                              2000, 5000, 10000, 20000, 50000,
                              100000, 200000, 500000, 1000000 };

// 12 muc ma tran vuong n x n, tu 10 den 1000
vector<int> KICH_THUOC_2D = { 10, 20, 30, 50, 70, 100, 150, 200, 300, 500, 700, 1000 };

// "ngaunhien" = am lan duong, "toanam" = toan so am (truong hop bien)
vector<string> LOAI_DU_LIEU = { "ngaunhien", "toanam" };

int SO_BO = 5;   // moi muc kich thuoc co 5 bo du lieu


// Seed co dinh cho tung file -> chay lai sinh dung file cu
unsigned hatGiong(int n, int loai, int bo) {
    return n * 100 + bo * 10 + loai;
}


// Ten file, vd: tests/1d_n1000_ngaunhien_3.txt
string tenFile1D(int n, string loai, int bo) {
    return "tests/1d_n" + to_string(n) + "_" + loai + "_" + to_string(bo) + ".txt";
}


string tenFile2D(int n, string loai, int bo) {
    return "tests/2d_n" + to_string(n) + "_" + loai + "_" + to_string(bo) + ".txt";
}


// ngaunhien: [-1000, 1000]; toanam: [-1000, -1]
long long giaTriNgauNhien(string loai) {
    if (loai == "ngaunhien") {
        return (long long)(rand() % 2001) - 1000;
    }
    return -(long long)(rand() % 1000) - 1;
}


// Lua chon 3: sinh bo test vao thu muc tests/
// File 1D: dong 1 = n, dong 2 = n so. File 2D: dong 1 = so hang, so cot; sau do moi dong 1 hang
void sinhBoTest() {
    for (int n : KICH_THUOC_1D) {
        for (int loai = 0; loai < (int)LOAI_DU_LIEU.size(); loai++) {
            for (int bo = 0; bo < SO_BO; bo++) {
                srand(hatGiong(n, loai, bo));

                ofstream f(tenFile1D(n, LOAI_DU_LIEU[loai], bo));
                if (!f) {
                    cout << "Khong tao duoc file. Da tao thu muc tests chua?\n";
                    return;
                }

                f << n << "\n";
                for (int i = 0; i < n; i++) {
                    f << giaTriNgauNhien(LOAI_DU_LIEU[loai]) << " ";
                }
                f << "\n";
            }
        }
        cout << "Xong 1D n = " << n << "\n";
    }

    for (int n : KICH_THUOC_2D) {
        for (int loai = 0; loai < (int)LOAI_DU_LIEU.size(); loai++) {
            for (int bo = 0; bo < SO_BO; bo++) {
                srand(hatGiong(n, loai, bo));

                ofstream f(tenFile2D(n, LOAI_DU_LIEU[loai], bo));
                if (!f) {
                    cout << "Khong tao duoc file. Da tao thu muc tests chua?\n";
                    return;
                }

                f << n << " " << n << "\n";
                for (int i = 0; i < n; i++) {
                    for (int j = 0; j < n; j++) {
                        f << giaTriNgauNhien(LOAI_DU_LIEU[loai]) << " ";
                    }
                    f << "\n";
                }
            }
        }
        cout << "Xong 2D n = " << n << "\n";
    }

    cout << "Da sinh xong bo test trong thu muc tests/\n";
}


// Doc file 1D
vector<long long> docMang(string tenFile) {
    ifstream f(tenFile);
    if (!f) {
        cout << "Khong mo duoc " << tenFile << ". Da chay sinh bo test chua?\n";
        exit(1);
    }

    int n;
    f >> n;

    vector<long long> a(n);
    for (int i = 0; i < n; i++) {
        f >> a[i];
    }

    return a;
}


// Doc file 2D
vector<vector<long long>> docMaTran(string tenFile) {
    ifstream f(tenFile);
    if (!f) {
        cout << "Khong mo duoc " << tenFile << ". Da chay sinh bo test chua?\n";
        exit(1);
    }

    int soHang, soCot;
    f >> soHang >> soCot;

    vector<vector<long long>> maTran(soHang, vector<long long>(soCot));
    for (int i = 0; i < soHang; i++) {
        for (int j = 0; j < soCot; j++) {
            f >> maTran[i][j];
        }
    }

    return maTran;
}
