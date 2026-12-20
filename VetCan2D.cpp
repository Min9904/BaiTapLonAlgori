#include "BaiTap.h"

// Vet can 2D O(m^2 n^2): thu moi hinh chu nhat, tinh tong trong O(1) nho tong tien to 2D
// tienTo[i][j] = tong cac o maTran[0..i-1][0..j-1]
KetQua2D vetCan2D(const vector<vector<long long>>& maTran) {
    int soHang = (int)maTran.size();
    int soCot = (int)maTran[0].size();

    vector<vector<long long>> tienTo(soHang + 1, vector<long long>(soCot + 1, 0));
    for (int i = 0; i < soHang; i++) {
        for (int j = 0; j < soCot; j++) {
            tienTo[i + 1][j + 1] = maTran[i][j] + tienTo[i][j + 1] + tienTo[i + 1][j] - tienTo[i][j];
        }
    }
    soPhepToan += (long long)soHang * soCot;

    KetQua2D totNhat = { maTran[0][0], 1, 1, 1, 1 };
    for (int h1 = 0; h1 < soHang; h1++) {
        for (int h2 = h1; h2 < soHang; h2++) {
            for (int c1 = 0; c1 < soCot; c1++) {
                for (int c2 = c1; c2 < soCot; c2++) {
                    long long tong = tienTo[h2 + 1][c2 + 1] - tienTo[h1][c2 + 1]
                                   - tienTo[h2 + 1][c1] + tienTo[h1][c1];
                    soPhepToan++;
                    if (tong > totNhat.tong) totNhat = { tong, h1 + 1, c1 + 1, h2 + 1, c2 + 1 };
                }
            }
        }
    }
    return totNhat;
}
