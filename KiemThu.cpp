#include "BaiTap.h"

int soLoi = 0;


void kiemTra1D(string tenTest, vector<long long> a, long long tongDung, int jDung, int kDung) {
    string tenGiaiThuat[4] = { "vetCan", "vetCanTienTo", "chiaDeTri", "quyHoachDong" };
    KetQua kq[4] = { vetCan(a), vetCanTienTo(a), chiaDeTri(a), quyHoachDong(a) };

    for (int i = 0; i < 4; i++) {
        bool dungTong = (kq[i].tong == tongDung);
        bool dungViTri = (kq[i].j == jDung && kq[i].k == kDung);
        bool dung = dungTong && dungViTri;

        if (!dung) {
            soLoi++;
        }

        cout << (dung ? "[DUNG] " : "[SAI]  ")
             << tenTest << " / " << tenGiaiThuat[i]
             << ": tong=" << kq[i].tong
             << " j=" << kq[i].j
             << " k=" << kq[i].k << "\n";
    }
}


void kiemTra2D(string tenTest, vector<vector<long long>> maTran, long long tongDung,
               int h1, int c1, int h2, int c2) {
    string tenGiaiThuat[2] = { "vetCan2D", "quyHoachDong2D" };
    KetQua2D kq[2] = { vetCan2D(maTran), quyHoachDong2D(maTran) };

    for (int i = 0; i < 2; i++) {
        bool dungTong = (kq[i].tong == tongDung);
        bool dungGocTren = (kq[i].h1 == h1 && kq[i].c1 == c1);
        bool dungGocDuoi = (kq[i].h2 == h2 && kq[i].c2 == c2);
        bool dung = dungTong && dungGocTren && dungGocDuoi;

        if (!dung) {
            soLoi++;
        }

        cout << (dung ? "[DUNG] " : "[SAI]  ")
             << tenTest << " / " << tenGiaiThuat[i]
             << ": tong=" << kq[i].tong
             << " (" << kq[i].h1 << "," << kq[i].c1 << ")"
             << "->(" << kq[i].h2 << "," << kq[i].c2 << ")\n";
    }
}


void kiemTraNho() {
    soLoi = 0;

    kiemTra1D("vi du LeetCode 53", { -2, 1, -3, 4, -1, 2, 1, -5, 4 }, 6, 4, 7);
    kiemTra1D("toan am",           { -3, -1, -2 },                    -1, 2, 2);
    kiemTra1D("1 phan tu",         { 5 },                              5, 1, 1);
    kiemTra1D("toan duong",        { 1, 2, 3 },                        6, 1, 3);
    kiemTra1D("max o cuoi",        { 2, -5, 3 },                       3, 3, 3);
    kiemTra1D("ca day",            { 5, -2, 5 },                       8, 1, 3);
    kiemTra1D("cat qua giua",      { -1, 3, 4, -1 },                   7, 2, 3);

    kiemTra2D("ma tran 4x5",
              { {  1,  2, -1, -4, -20 },
                { -8, -3,  4,  2,   1 },
                {  3,  8, 10,  1,   3 },
                { -4, -1,  1,  7,  -6 } },
              29, 2, 2, 4, 4);

    kiemTra2D("ma tran toan am",
              { { -5, -2 },
                { -3, -4 } },
              -2, 1, 2, 1, 2);

    if (soLoi == 0) {
        cout << "\nTAT CA DEU DUNG\n";
    }
    else {
        cout << "\nCO TEST SAI\n";
    }
}


long long tongDoan(const vector<long long>& a, int j, int k) {
    return accumulate(a.begin() + j - 1, a.begin() + k, 0LL);
}


long long tongHinh(const vector<vector<long long>>& maTran, KetQua2D kq) {
    long long tong = 0;

    for (int i = kq.h1 - 1; i < kq.h2; i++) {
        tong += accumulate(maTran[i].begin() + kq.c1 - 1, maTran[i].begin() + kq.c2, 0LL);
    }

    return tong;
}


void kiemThuNgauNhien() {
    srand(12345);
    int soSai = 0;

    for (int lan = 0; lan < 2000; lan++) {
        int n = rand() % 60 + 1;
        vector<long long> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = (long long)(rand() % 41) - 20;
        }

        KetQua kq[4] = { vetCan(a), vetCanTienTo(a), chiaDeTri(a), quyHoachDong(a) };

        for (int i = 0; i < 4; i++) {
            bool cungTong = (kq[i].tong == kq[0].tong);
            bool viTriHopLe = (1 <= kq[i].j && kq[i].j <= kq[i].k && kq[i].k <= n);
            bool viTriKhopTong = viTriHopLe && (tongDoan(a, kq[i].j, kq[i].k) == kq[i].tong);

            if (!(cungTong && viTriHopLe && viTriKhopTong)) {
                soSai++;
            }
        }
    }

    for (int lan = 0; lan < 500; lan++) {
        int soHang = rand() % 15 + 1;
        int soCot = rand() % 15 + 1;
        vector<vector<long long>> maTran(soHang, vector<long long>(soCot));
        for (int i = 0; i < soHang; i++) {
            for (int j = 0; j < soCot; j++) {
                maTran[i][j] = (long long)(rand() % 41) - 20;
            }
        }

        KetQua2D vc = vetCan2D(maTran);
        KetQua2D qh = quyHoachDong2D(maTran);

        bool cungTong = (vc.tong == qh.tong);
        bool vcKhopTong = (tongHinh(maTran, vc) == vc.tong);
        bool qhKhopTong = (tongHinh(maTran, qh) == qh.tong);

        if (!(cungTong && vcKhopTong && qhKhopTong)) {
            soSai++;
        }
    }

    if (soSai == 0) {
        cout << "Kiem thu ngau nhien: DUNG het\n";
    }
    else {
        cout << "Kiem thu ngau nhien: CO " << soSai << " LOI\n";
    }
}


void thuDuLieuMoi() {
    cout << "1 = day 1D, 2 = ma tran 2D: ";
    int loai;
    cin >> loai;

    if (loai == 1) {
        cout << "Nhap n roi n so: ";
        int n;
        cin >> n;
        vector<long long> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }

        string ten[4] = { "vetCan", "vetCanTienTo", "chiaDeTri", "quyHoachDong" };
        KetQua kq[4] = { vetCan(a), vetCanTienTo(a), chiaDeTri(a), quyHoachDong(a) };

        for (int i = 0; i < 4; i++) {
            cout << ten[i] << ": tong=" << kq[i].tong
                 << " j=" << kq[i].j
                 << " k=" << kq[i].k << "\n";
        }
    }
    else {
        cout << "Nhap so hang, so cot, roi tung hang: ";
        int soHang, soCot;
        cin >> soHang >> soCot;
        vector<vector<long long>> maTran(soHang, vector<long long>(soCot));
        for (int i = 0; i < soHang; i++) {
            for (int j = 0; j < soCot; j++) {
                cin >> maTran[i][j];
            }
        }

        string ten[2] = { "vetCan2D", "quyHoachDong2D" };
        KetQua2D kq[2] = { vetCan2D(maTran), quyHoachDong2D(maTran) };

        for (int i = 0; i < 2; i++) {
            cout << ten[i] << ": tong=" << kq[i].tong
                 << " (" << kq[i].h1 << "," << kq[i].c1 << ")"
                 << "->(" << kq[i].h2 << "," << kq[i].c2 << ")\n";
        }
    }
}
