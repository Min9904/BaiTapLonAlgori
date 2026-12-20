#include "BaiTap.h"

KetQua vetCanTienTo(const vector<long long>& a) {
    int n = (int)a.size();
    vector<long long> tienTo(n + 1, 0);
    partial_sum(a.begin(), a.end(), tienTo.begin() + 1);
    soPhepToan += n;

    KetQua totNhat = { a[0], 1, 1 };
    for (int j = 0; j < n; j++) {
        for (int k = j; k < n; k++) {
            long long tong = tienTo[k + 1] - tienTo[j];
            soPhepToan++;
            if (tong > totNhat.tong) totNhat = { tong, j + 1, k + 1 };
        }
    }
    return totNhat;
}
