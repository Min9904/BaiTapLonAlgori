#include "BaiTap.h"

// Quy hoach dong (Kadane) O(n): hienTai = tong lon nhat cua doan KET THUC tai i
KetQua quyHoachDong(const vector<long long>& a) {
    KetQua totNhat = { a[0], 1, 1 };
    long long hienTai = a[0];
    int batDau = 0;

    for (int i = 1; i < (int)a.size(); i++) {
        if (hienTai < 0) { hienTai = a[i]; batDau = i; }   // doan cu am -> bo, bat dau lai tai i
        else hienTai += a[i];                              // noi tiep doan cu

        if (hienTai > totNhat.tong) totNhat = { hienTai, batDau + 1, i + 1 };
        soPhepToan += 2;
    }
    return totNhat;
}
