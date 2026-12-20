#include "BaiTap.h"

// Vet can O(n^3): thu moi cap (j, k), moi lan cong lai a[j..k] tu dau
KetQua vetCan(const vector<long long>& a) {
    int n = (int)a.size();
    KetQua totNhat = { a[0], 1, 1 };

    for (int j = 0; j < n; j++) {
        for (int k = j; k < n; k++) {
            long long tong = accumulate(a.begin() + j, a.begin() + k + 1, 0LL);
            soPhepToan += k - j + 2;   // (k - j + 1) phep cong + 1 phep so sanh
            if (tong > totNhat.tong) totNhat = { tong, j + 1, k + 1 };
        }
    }
    return totNhat;
}
