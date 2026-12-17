#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <chrono>
#include <cmath>
#include <cstdlib>
using namespace std;

// Ket qua 1D: tong lon nhat va vi tri (j, k), danh so tu 1 nhu de bai
struct KetQua {
    long long tong;
    int j, k;
};

// Ket qua 2D: tong lon nhat va hinh chu nhat (h1, c1) -> (h2, c2)
// h = hang, c = cot, danh so tu 1
struct KetQua2D {
    long long tong;
    int h1, c1, h2, c2;
};

// Bo dem phep toan co ban (phep cong / phep so sanh)
// Truoc moi lan chay mot giai thuat: dat soPhepToan = 0
long long soPhepToan = 0;


// Thu moi cap (j, k), moi lan cong lai a[j..k] tu dau
KetQua vetCan(const vector<long long>& a) {
    int n = a.size();
    KetQua totNhat = { a[0], 1, 1 };          // tam lay phan tu dau lam dap an

    for (int j = 0; j < n; j++) {           // vi tri bat dau
        for (int k = j; k < n; k++) {       // vi tri ket thuc
            long long tong = 0;
            for (int i = j; i <= k; i++) {  // cong a[j] + ... + a[k]
                tong += a[i];
                soPhepToan++;               // 1 phep cong
            }
            soPhepToan++;                   // 1 phep so sanh ben duoi
            if (tong > totNhat.tong) {
                totNhat = { tong, j + 1, k + 1 };   // +1 vi de bai danh so tu 1
            }
        }
    }
    return totNhat;
}

// tienTo[i] = a[0] + a[1] + ... + a[i-1]   (tienTo[0] = 0)
// => tong a[j..k] = tienTo[k+1] - tienTo[j]   (chi 1 phep tru)
KetQua vetCanTienTo(const vector<long long>& a) {
    int n = a.size();

    // Buoc 1: tinh mang tong tien to, O(n)
    vector<long long> tienTo(n + 1, 0);
    for (int i = 0; i < n; i++) {
        tienTo[i + 1] = tienTo[i] + a[i];
        soPhepToan++;
    }

    // Buoc 2: thu moi cap (j, k) nhu vet can, nhung tinh tong trong O(1)
    KetQua totNhat = { a[0], 1, 1 };
    for (int j = 0; j < n; j++) {
        for (int k = j; k < n; k++) {
            long long tong = tienTo[k + 1] - tienTo[j];
            soPhepToan++;                   // 1 phep tru + so sanh, tinh la 1 buoc
            if (tong > totNhat.tong) {
                totNhat = { tong, j + 1, k + 1 };
            }
        }
    }
    return totNhat;
}

// (1) Day con tot nhat DI QUA diem giua: bat buoc chua ca a[giua] va a[giua+1]
KetQua quaGiua(const vector<long long>& a, int trai, int giua, int phai) {
    // Nua trai: di tu giua lui ve trai, tim tong lon nhat ket thuc tai giua
    long long tong = 0;
    long long totTrai = a[giua];
    int viTriJ = giua;
    for (int i = giua; i >= trai; i--) {
        tong += a[i];
        soPhepToan++;
        if (tong > totTrai) {
            totTrai = tong;
            viTriJ = i;
        }
    }

    // Nua phai: di tu giua+1 toi phai, tim tong lon nhat bat dau tai giua+1
    tong = 0;
    long long totPhai = a[giua + 1];
    int viTriK = giua + 1;
    for (int i = giua + 1; i <= phai; i++) {
        tong += a[i];
        soPhepToan++;
        if (tong > totPhai) {
            totPhai = tong;
            viTriK = i;
        }
    }

    return { totTrai + totPhai, viTriJ, viTriK };
}

// (2) Phan de quy: tim dap an trong doan a[trai..phai]
KetQua chiaDeTriDeQuy(const vector<long long>& a, int trai, int phai) {
    if (trai == phai) {
        return { a[trai], trai, trai };       // chi 1 phan tu: dap an la chinh no
    }
    int giua = (trai + phai) / 2;

    KetQua T = chiaDeTriDeQuy(a, trai, giua);       // nam han o nua trai
    KetQua P = chiaDeTriDeQuy(a, giua + 1, phai);   // nam han o nua phai
    KetQua G = quaGiua(a, trai, giua, phai);        // cat qua diem giua

    soPhepToan += 2;                        // 2 phep so sanh de chon max
    if (T.tong >= P.tong && T.tong >= G.tong) return T;
    if (G.tong >= P.tong) return G;
    return P;
}

// (3) Ham goi tu ngoai: chay de quy tren ca mang, roi doi vi tri sang danh so tu 1
KetQua chiaDeTri(const vector<long long>& a) {
    KetQua kq = chiaDeTriDeQuy(a, 0, a.size() - 1);
    kq.j++;
    kq.k++;
    return kq;
}

// hienTai = tong lon nhat cua day con KET THUC tai vi tri i
// Tai moi i: neu hienTai cu dang am thi bo di, bat dau lai tu a[i]
//            nguoc lai thi noi them a[i] vao
KetQua quyHoachDong(const vector<long long>& a) {
    int n = a.size();
    KetQua totNhat = { a[0], 1, 1 };
    long long hienTai = a[0];
    int batDau = 0;                         // vi tri bat dau cua doan dang xet

    for (int i = 1; i < n; i++) {
        soPhepToan++;
        if (hienTai < 0) {
            hienTai = a[i];                 // doan cu chi lam giam tong -> bo
            batDau = i;
        }
        else {
            hienTai += a[i];                // noi tiep doan cu
        }

        soPhepToan++;
        if (hienTai > totNhat.tong) {
            totNhat = { hienTai, batDau + 1, i + 1 };
        }
    }
    return totNhat;
}

// Thu moi hinh chu nhat (h1, c1) -> (h2, c2)
// Tinh tong moi hinh trong O(1) nho mang tong tien to 2D:
// tienTo[i][j] = tong cac o maTran[0..i-1][0..j-1]
KetQua2D vetCan2D(const vector<vector<long long>>& maTran) {
    int soHang = maTran.size(), soCot = maTran[0].size();

    // Buoc 1: tinh tong tien to 2D, O(m*n)
    vector<vector<long long>> tienTo(soHang + 1, vector<long long>(soCot + 1, 0));
    for (int i = 0; i < soHang; i++) {
        for (int j = 0; j < soCot; j++) {
            tienTo[i + 1][j + 1] = maTran[i][j] + tienTo[i][j + 1]
            + tienTo[i + 1][j] - tienTo[i][j];
            soPhepToan++;
        }
    }

    // Buoc 2: thu moi hinh chu nhat
    KetQua2D totNhat = { maTran[0][0], 1, 1, 1, 1 };
    for (int h1 = 0; h1 < soHang; h1++)             // hang tren
        for (int h2 = h1; h2 < soHang; h2++)        // hang duoi
            for (int c1 = 0; c1 < soCot; c1++)      // cot trai
                for (int c2 = c1; c2 < soCot; c2++) {   // cot phai
                    long long tong = tienTo[h2 + 1][c2 + 1] - tienTo[h1][c2 + 1]
                    - tienTo[h2 + 1][c1] + tienTo[h1][c1];
                    soPhepToan++;
                    if (tong > totNhat.tong) {
                        totNhat = { tong, h1 + 1, c1 + 1, h2 + 1, c2 + 1 };
                    }
                }
                return totNhat;
}


// Co dinh hang tren h1 va hang duoi h2.
// Cong don tung cot tu h1 den h2 vao mang cot[] -> duoc 1 day 1D.
// Chay quyHoachDong (Kadane 1D) tren cot[] de chon cot trai, cot phai tot nhat.
KetQua2D quyHoachDong2D(const vector<vector<long long>>& maTran) {
    int soHang = maTran.size(), soCot = maTran[0].size();
    KetQua2D totNhat = { maTran[0][0], 1, 1, 1, 1 };
    vector<long long> cot(soCot);

    for (int h1 = 0; h1 < soHang; h1++) {           // hang tren
        cot.assign(soCot, 0);                       // reset khi doi hang tren
        for (int h2 = h1; h2 < soHang; h2++) {      // hang duoi
            for (int c = 0; c < soCot; c++) {
                cot[c] += maTran[h2][c];            // cot[c] = tong maTran[h1..h2][c]
                soPhepToan++;
            }
            KetQua kq = quyHoachDong(cot);          // kq.j, kq.k da danh so tu 1
            if (kq.tong > totNhat.tong) {
                totNhat = { kq.tong, h1 + 1, kq.j, h2 + 1, kq.k };
            }
        }
    }
    return totNhat;
}


int soLoi = 0;      // dem so lan sai

// Chay ca 4 giai thuat 1D tren mang a, so voi dap an dung
void kiemTra1D(string tenTest, vector<long long> a, long long tongDung, int jDung, int kDung) {
    string tenGiaiThuat[4] = { "vetCan", "vetCanTienTo", "chiaDeTri", "quyHoachDong" };
    KetQua kq[4] = { vetCan(a), vetCanTienTo(a), chiaDeTri(a), quyHoachDong(a) };
    for (int i = 0; i < 4; i++) {
        bool dung = (kq[i].tong == tongDung && kq[i].j == jDung && kq[i].k == kDung);
        if (!dung) soLoi++;
        cout << (dung ? "[DUNG] " : "[SAI]  ") << tenTest << " / " << tenGiaiThuat[i]
        << ": tong=" << kq[i].tong << " j=" << kq[i].j << " k=" << kq[i].k << "\n";
    }
}

// Chay ca 2 giai thuat 2D tren ma tran, so voi dap an dung
void kiemTra2D(string tenTest, vector<vector<long long>> maTran, long long tongDung,
               int h1, int c1, int h2, int c2) {
    string tenGiaiThuat[2] = { "vetCan2D", "quyHoachDong2D" };
    KetQua2D kq[2] = { vetCan2D(maTran), quyHoachDong2D(maTran) };
    for (int i = 0; i < 2; i++) {
        bool dung = (kq[i].tong == tongDung && kq[i].h1 == h1 && kq[i].c1 == c1
        && kq[i].h2 == h2 && kq[i].c2 == c2);
        if (!dung) soLoi++;
        cout << (dung ? "[DUNG] " : "[SAI]  ") << tenTest << " / " << tenGiaiThuat[i]
        << ": tong=" << kq[i].tong << " (" << kq[i].h1 << "," << kq[i].c1
        << ")->(" << kq[i].h2 << "," << kq[i].c2 << ")\n";
    }
               }

               void kiemTraNho() {
                   soLoi = 0;
                   // Moi test chon sao cho dap an la DUY NHAT, de so sanh duoc ca vi tri
                   //        ten test             mang a                            tong  j  k
                   kiemTra1D("vi du LeetCode 53", { -2, 1, -3, 4, -1, 2, 1, -5, 4 }, 6, 4, 7);
                   kiemTra1D("toan am", { -3, -1, -2 }, -1, 2, 2);
                   kiemTra1D("1 phan tu", { 5 }, 5, 1, 1);
                   kiemTra1D("toan duong", { 1, 2, 3 }, 6, 1, 3);
                   kiemTra1D("max o cuoi", { 2, -5, 3 }, 3, 3, 3);
                   kiemTra1D("ca day", { 5, -2, 5 }, 8, 1, 3);
                   kiemTra1D("cat qua giua", { -1, 3, 4, -1 }, 7, 2, 3);

                   //                        ma tran                         tong h1 c1 h2 c2
                   kiemTra2D("ma tran 4x5", { { 1,  2, -1, -4, -20 },
                             { -8, -3,  4,  2,   1 },
                             { 3,  8, 10,  1,   3 },
                             { -4, -1,  1,  7,  -6 } }, 29, 2, 2, 4, 4);
                   kiemTra2D("ma tran toan am", { { -5, -2 },
                             { -3, -4 } }, -2, 1, 2, 1, 2);

                   cout << (soLoi == 0 ? "\nTAT CA DEU DUNG\n" : "\nCO TEST SAI\n");
               }

               // Tinh lai tong a[j..k] (j, k danh so tu 1) de kiem tra vi tri tra ve co that dung
               long long tongDoan(const vector<long long>& a, int j, int k) {
                   long long tong = 0;
                   for (int i = j - 1; i <= k - 1; i++) tong += a[i];
                   return tong;
               }

               // Tinh lai tong hinh chu nhat ma giai thuat 2D tra ve
               long long tongHinh(const vector<vector<long long>>& maTran, KetQua2D kq) {
                   long long tong = 0;
                   for (int i = kq.h1 - 1; i <= kq.h2 - 1; i++)
                       for (int j = kq.c1 - 1; j <= kq.c2 - 1; j++)
                           tong += maTran[i][j];
                   return tong;
               }

               void kiemThuNgauNhien() {
                   srand(12345);                           // seed co dinh -> chay lai ra dung ket qua cu
                   int soSai = 0;

                   // 1D: 2000 mang ngau nhien, do dai 1..60, gia tri trong [-20, 20]
                   for (int lan = 0; lan < 2000; lan++) {
                       int n = rand() % 60 + 1;
                       vector<long long> a(n);
                       for (int i = 0; i < n; i++) a[i] = (long long)(rand() % 41) - 20;

                       KetQua kq[4] = { vetCan(a), vetCanTienTo(a), chiaDeTri(a), quyHoachDong(a) };
                       for (int i = 0; i < 4; i++) {
                           bool dung = kq[i].tong == kq[0].tong                       // cung tong voi vet can
                           && 1 <= kq[i].j && kq[i].j <= kq[i].k && kq[i].k <= n   // vi tri hop le
                           && tongDoan(a, kq[i].j, kq[i].k) == kq[i].tong;  // vi tri khop voi tong
                           if (!dung) soSai++;
                       }
                   }

                   // 2D: 500 ma tran ngau nhien, kich thuoc 1..15 x 1..15
                   for (int lan = 0; lan < 500; lan++) {
                       int soHang = rand() % 15 + 1, soCot = rand() % 15 + 1;
                       vector<vector<long long>> maTran(soHang, vector<long long>(soCot));
                       for (int i = 0; i < soHang; i++)
                           for (int j = 0; j < soCot; j++) maTran[i][j] = (long long)(rand() % 41) - 20;

                           KetQua2D vc = vetCan2D(maTran), qh = quyHoachDong2D(maTran);
                       if (vc.tong != qh.tong || tongHinh(maTran, vc) != vc.tong
                           || tongHinh(maTran, qh) != qh.tong) soSai++;
                   }

                   cout << (soSai == 0 ? "Kiem thu ngau nhien: DUNG het\n"
                   : "Kiem thu ngau nhien: CO " + to_string(soSai) + " LOI\n");
               }

               // Cac muc kich thuoc day 1D (18 muc, tu 10 den 10^6)
               vector<int> KICH_THUOC_1D = { 10, 20, 50, 100, 200, 300, 500, 700, 1000,
                   2000, 5000, 10000, 20000, 50000,
                   100000, 200000, 500000, 1000000 };

                   // Cac muc kich thuoc ma tran vuong n x n (12 muc, tu 10x10 den 1000x1000)
                   vector<int> KICH_THUOC_2D = { 10, 20, 30, 50, 70, 100, 150, 200, 300, 500, 700, 1000 };

                   // Loai du lieu: "ngaunhien" = so am lan duong, "toanam" = toan so am (truong hop bien)
                   vector<string> LOAI_DU_LIEU = { "ngaunhien", "toanam" };

                   int SO_BO = 5;          // moi muc kich thuoc co 5 bo du lieu
                   int SO_LAN_CHAY = 5;    // moi bo du lieu chay 5 lan khi do

                   // Seed co dinh cho tung file -> chay lai se sinh ra dung file cu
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

                   // Sinh 1 so ngau nhien theo loai du lieu
                   long long giaTriNgauNhien(string loai) {
                       if (loai == "ngaunhien") return (long long)(rand() % 2001) - 1000;   // [-1000, 1000]
                       return -(long long)(rand() % 1000) - 1;                              // [-1000, -1]
                   }

                   void sinhBoTest() {
                       // ---- File 1D: dong 1 = n, dong 2 = n so ----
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
                                   for (int i = 0; i < n; i++) f << giaTriNgauNhien(LOAI_DU_LIEU[loai]) << " ";
                                   f << "\n";
                               }
                           }
                           cout << "Xong 1D n = " << n << "\n";
                       }

                       // ---- File 2D: dong 1 = so hang, so cot; sau do moi dong 1 hang ----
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
                                       for (int j = 0; j < n; j++) f << giaTriNgauNhien(LOAI_DU_LIEU[loai]) << " ";
                                       f << "\n";
                                   }
                               }
                           }
                           cout << "Xong 2D n = " << n << "\n";
                       }

                       cout << "Da sinh xong bo test trong thu muc tests/\n";
                   }

                   // Doc file 1D: dong 1 = n, dong 2 = n so
                   vector<long long> docMang(string tenFile) {
                       ifstream f(tenFile);
                       if (!f) {
                           cout << "Khong mo duoc " << tenFile << ". Da chay sinh bo test chua?\n";
                           exit(1);
                       }
                       int n;
                       f >> n;
                       vector<long long> a(n);
                       for (int i = 0; i < n; i++) f >> a[i];
                       return a;
                   }

                   // Doc file 2D: dong 1 = so hang, so cot; sau do tung hang
                   vector<vector<long long>> docMaTran(string tenFile) {
                       ifstream f(tenFile);
                       if (!f) {
                           cout << "Khong mo duoc " << tenFile << ". Da chay sinh bo test chua?\n";
                           exit(1);
                       }
                       int soHang, soCot;
                       f >> soHang >> soCot;
                       vector<vector<long long>> maTran(soHang, vector<long long>(soCot));
                       for (int i = 0; i < soHang; i++)
                           for (int j = 0; j < soCot; j++) f >> maTran[i][j];
                           return maTran;
                   }

                   double trungBinh(const vector<double>& v) {
                       double tong = 0;
                       for (double x : v) tong += x;
                       return tong / v.size();
                   }

                   // Do lech chuan mau (chia cho so phan tu - 1)
                   double doLechChuan(const vector<double>& v) {
                       double tb = trungBinh(v), tong = 0;
                       for (double x : v) tong += (x - tb) * (x - tb);
                       return sqrt(tong / (v.size() - 1));
                   }
                   // So thu tu giai thuat: 0..3 la 1D, 4..5 la 2D
                   string TEN_GIAI_THUAT[6] = { "vetCan_n3", "vetCanTienTo_n2", "chiaDeTri_nlogn",
                       "quyHoachDong_n", "vetCan2D_n4", "quyHoachDong2D_n3" };

                       // n lon nhat ma moi giai thuat duoc chay (giai thuat cham chay qua lau voi n lon)
                       int N_TOI_DA[6] = { 1000, 20000, 1000000, 1000000, 200, 1000 };

                       long long chay1D(int so, const vector<long long>& a) {
                           if (so == 0) return vetCan(a).tong;
                           if (so == 1) return vetCanTienTo(a).tong;
                           if (so == 2) return chiaDeTri(a).tong;
                           return quyHoachDong(a).tong;
                       }

                       long long chay2D(int so, const vector<vector<long long>>& maTran) {
                           if (so == 4) return vetCan2D(maTran).tong;
                           return quyHoachDong2D(maTran).tong;
                       }

                       void doDac() {
                           // So lieu tho: moi dong la 1 lan chay
                           ofstream fTho("results/solieu_tho.csv");
                           if (!fTho) {
                               cout << "Khong tao duoc file. Da tao thu muc results chua?\n";
                               return;
                           }
                           fTho << "giaithuat,n,loai,bo,lan,thoigian_ms,sopheptoan,tong\n";

                           // So lieu tong hop: trung binh + do lech chuan cua 25 lan chay (5 bo x 5 lan)
                           ofstream fTongHop("results/solieu_tonghop.csv");
                           fTongHop << "giaithuat,n,loai,tb_ms,dlc_ms,tb_sopheptoan,dlc_sopheptoan,solan\n";

                           for (int so = 0; so < 6; so++) {
                               vector<int> cacKichThuoc = (so <= 3) ? KICH_THUOC_1D : KICH_THUOC_2D;

                               for (int n : cacKichThuoc) {
                                   if (n > N_TOI_DA[so]) continue;         // bo qua n qua lon voi giai thuat cham

                                   for (string loai : LOAI_DU_LIEU) {
                                       vector<double> cacThoiGian, cacSoPhepToan;

                                       for (int bo = 0; bo < SO_BO; bo++) {
                                           // Doc file TRUOC khi bam gio, de khong tinh thoi gian doc file
                                           vector<long long> a;
                                           vector<vector<long long>> maTran;
                                           if (so <= 3) a = docMang(tenFile1D(n, loai, bo));
                                           else         maTran = docMaTran(tenFile2D(n, loai, bo));

                                           for (int lan = 0; lan < SO_LAN_CHAY; lan++) {
                                               soPhepToan = 0;
                                               auto batDauDo = chrono::steady_clock::now();
                                               long long tong = (so <= 3) ? chay1D(so, a) : chay2D(so, maTran);
                                               auto ketThucDo = chrono::steady_clock::now();
                                               double ms = chrono::duration<double, milli>(ketThucDo - batDauDo).count();

                                               fTho << TEN_GIAI_THUAT[so] << "," << n << "," << loai << ","
                                               << bo << "," << lan << "," << ms << ","
                                               << soPhepToan << "," << tong << "\n";
                                               cacThoiGian.push_back(ms);
                                               cacSoPhepToan.push_back((double)soPhepToan);
                                           }
                                       }

                                       fTongHop << TEN_GIAI_THUAT[so] << "," << n << "," << loai << ","
                                       << trungBinh(cacThoiGian) << "," << doLechChuan(cacThoiGian) << ","
                                       << trungBinh(cacSoPhepToan) << "," << doLechChuan(cacSoPhepToan) << ","
                                       << cacThoiGian.size() << "\n";
                                       cout << TEN_GIAI_THUAT[so] << " n=" << n << " " << loai << ": "
                                       << trungBinh(cacThoiGian) << " ms\n";
                                   }
                               }
                           }
                           cout << "Xong. Xem results/solieu_tho.csv va results/solieu_tonghop.csv\n";
                       }



                       // Nhap du lieu moi tu ban phim, chay tat ca giai thuat (dung khi van dap)
                       void thuDuLieuMoi() {
                           cout << "1 = day 1D, 2 = ma tran 2D: ";
                           int loai;
                           cin >> loai;
                           if (loai == 1) {
                               cout << "Nhap n roi n so: ";
                               int n;
                               cin >> n;
                               vector<long long> a(n);
                               for (int i = 0; i < n; i++) cin >> a[i];
                               string ten[4] = { "vetCan", "vetCanTienTo", "chiaDeTri", "quyHoachDong" };
                               KetQua kq[4] = { vetCan(a), vetCanTienTo(a), chiaDeTri(a), quyHoachDong(a) };
                               for (int i = 0; i < 4; i++)
                                   cout << ten[i] << ": tong=" << kq[i].tong << " j=" << kq[i].j << " k=" << kq[i].k << "\n";
                           }
                           else {
                               cout << "Nhap so hang, so cot, roi tung hang: ";
                               int soHang, soCot;
                               cin >> soHang >> soCot;
                               vector<vector<long long>> maTran(soHang, vector<long long>(soCot));
                               for (int i = 0; i < soHang; i++)
                                   for (int j = 0; j < soCot; j++) cin >> maTran[i][j];
                                   string ten[2] = { "vetCan2D", "quyHoachDong2D" };
                               KetQua2D kq[2] = { vetCan2D(maTran), quyHoachDong2D(maTran) };
                               for (int i = 0; i < 2; i++)
                                   cout << ten[i] << ": tong=" << kq[i].tong << " (" << kq[i].h1 << "," << kq[i].c1
                                   << ")->(" << kq[i].h2 << "," << kq[i].c2 << ")\n";
                           }
                       }

                       int main() {
                           cout << "1. Chay bo test nho (dap an biet truoc)\n";
                           cout << "2. Kiem thu ngau nhien (so khop cac giai thuat)\n";
                           cout << "3. Sinh bo test vao thu muc tests/\n";
                           cout << "4. Do dac, ghi ket qua vao thu muc results/\n";
                           cout << "5. Nhap du lieu moi, chay thu (van dap)\n";
                           cout << "Chon: ";
                           int chon;
                           cin >> chon;

                           if (chon == 1) kiemTraNho();
                           else if (chon == 2) kiemThuNgauNhien();
                           else if (chon == 3) sinhBoTest();
                           else if (chon == 4) doDac();
                           else if (chon == 5) thuDuLieuMoi();
                           else cout << "Lua chon khong hop le\n";
                           return 0;
                       }
