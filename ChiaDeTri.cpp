#include "BaiTap.h"

// Doan tot nhat DI QUA diem giua: bat buoc chua ca a[giua] va a[giua+1]
KetQua quaGiua(const vector<long long>& a, int trai, int giua, int phai) {
    long long tong = 0;
    long long totTrai = a[giua];
    int j = giua;
    for (int i = giua; i >= trai; i--) {            // nua trai: tu giua lui ve trai
        tong += a[i];
        if (tong > totTrai) { totTrai = tong; j = i; }
    }

    tong = 0;
    long long totPhai = a[giua + 1];
    int k = giua + 1;
    for (int i = giua + 1; i <= phai; i++) {        // nua phai: tu giua+1 sang phai
        tong += a[i];
        if (tong > totPhai) { totPhai = tong; k = i; }
    }

    soPhepToan += phai - trai + 1;
    return { totTrai + totPhai, j, k };
}

// So sanh hai ket qua theo tong (dung cho max)
bool tongNhoHon(const KetQua& x, const KetQua& y) {
    return x.tong < y.tong;
}

// Chia de tri O(n log n): dap an nam han ben trai, han ben phai, hoac cat qua giua
KetQua chiaDeTriDeQuy(const vector<long long>& a, int trai, int phai) {
    if (trai == phai) return { a[trai], trai, trai };

    int giua = (trai + phai) / 2;
    KetQua T = chiaDeTriDeQuy(a, trai, giua);
    KetQua P = chiaDeTriDeQuy(a, giua + 1, phai);
    KetQua G = quaGiua(a, trai, giua, phai);

    soPhepToan += 2;
    return max({ T, G, P }, tongNhoHon);   // bang nhau thi uu tien T, roi G
}

// Ham goi tu ngoai: chay de quy tren ca mang, doi vi tri sang danh so tu 1
KetQua chiaDeTri(const vector<long long>& a) {
    KetQua kq = chiaDeTriDeQuy(a, 0, (int)a.size() - 1);
    return { kq.tong, kq.j + 1, kq.k + 1 };
}
