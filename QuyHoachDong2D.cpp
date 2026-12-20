#include "BaiTap.h"

// Kadane 2D O(m^2 n): co dinh hang tren h1 va hang duoi h2,
// cong don tung cot thanh 1 day 1D roi chay Kadane de chon cot trai, cot phai
KetQua2D quyHoachDong2D(const vector<vector<long long>>& maTran) {
    int soHang = (int)maTran.size();
    int soCot = (int)maTran[0].size();
    KetQua2D totNhat = { maTran[0][0], 1, 1, 1, 1 };

    for (int h1 = 0; h1 < soHang; h1++) {
        vector<long long> cot(soCot, 0);
        for (int h2 = h1; h2 < soHang; h2++) {
            // cot[c] += maTran[h2][c] voi moi cot c
            transform(cot.begin(), cot.end(), maTran[h2].begin(), cot.begin(), plus<long long>());
            soPhepToan += soCot;

            KetQua kq = quyHoachDong(cot);
            if (kq.tong > totNhat.tong) totNhat = { kq.tong, h1 + 1, kq.j, h2 + 1, kq.k };
        }
    }
    return totNhat;
}
