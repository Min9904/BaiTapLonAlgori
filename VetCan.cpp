#include "BaiTap.h"

KetQua vetCan(const vector<long long>& a) {
    int n = (int)a.size();
    KetQua totNhat = { a[0], 1, 1 };

    for (int j = 0; j < n; j++) {
        for (int k = j; k < n; k++) {
            long long tong = accumulate(a.begin() + j, a.begin() + k + 1, 0LL);
            soPhepToan += k - j + 2;
            if (tong > totNhat.tong) totNhat = { tong, j + 1, k + 1 };
        }
    }
    return totNhat;
}
