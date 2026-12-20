#include "BaiTap.h"

int SO_LAN_CHAY = 5;

string TEN_GIAI_THUAT[6] = { "vetCan_n3", "vetCanTienTo_n2", "chiaDeTri_nlogn",
                             "quyHoachDong_n", "vetCan2D_n4", "quyHoachDong2D_n3" };

int N_TOI_DA[6] = { 1000, 20000, 1000000, 1000000, 200, 1000 };


double trungBinh(const vector<double>& v) {
    return accumulate(v.begin(), v.end(), 0.0) / v.size();
}


double doLechChuan(const vector<double>& v) {
    double tb = trungBinh(v);
    double tong = 0;

    for (double x : v) {
        tong += (x - tb) * (x - tb);
    }

    return sqrt(tong / (v.size() - 1));
}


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
    ofstream fTho("results/solieu_tho.csv");
    if (!fTho) {
        cout << "Khong tao duoc file. Da tao thu muc results chua?\n";
        return;
    }
    fTho << "giaithuat,n,loai,bo,lan,thoigian_ms,sopheptoan,tong\n";

    ofstream fTongHop("results/solieu_tonghop.csv");
    fTongHop << "giaithuat,n,loai,tb_ms,dlc_ms,tb_sopheptoan,dlc_sopheptoan,solan\n";

    for (int so = 0; so < 6; so++) {
        bool la1D = (so <= 3);
        vector<int> cacKichThuoc;
        if (la1D) {
            cacKichThuoc = KICH_THUOC_1D;
        }
        else {
            cacKichThuoc = KICH_THUOC_2D;
        }

        for (int n : cacKichThuoc) {
            if (n > N_TOI_DA[so]) {
                continue;
            }

            for (string loai : LOAI_DU_LIEU) {
                vector<double> cacThoiGian;
                vector<double> cacSoPhepToan;

                for (int bo = 0; bo < SO_BO; bo++) {
                    vector<long long> a;
                    vector<vector<long long>> maTran;
                    if (la1D) {
                        a = docMang(tenFile1D(n, loai, bo));
                    }
                    else {
                        maTran = docMaTran(tenFile2D(n, loai, bo));
                    }

                    for (int lan = 0; lan < SO_LAN_CHAY; lan++) {
                        soPhepToan = 0;

                        auto batDauDo = chrono::steady_clock::now();
                        long long tong = la1D ? chay1D(so, a) : chay2D(so, maTran);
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
