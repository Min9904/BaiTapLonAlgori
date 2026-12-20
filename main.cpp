#include "BaiTap.h"

long long soPhepToan = 0;   // dat lai = 0 truoc moi lan chay mot giai thuat


int main() {
    cout << "1. Chay bo test nho (dap an biet truoc)\n";
    cout << "2. Kiem thu ngau nhien (so khop cac giai thuat)\n";
    cout << "3. Sinh bo test vao thu muc tests/\n";
    cout << "4. Do dac, ghi ket qua vao thu muc results/\n";
    cout << "5. Nhap du lieu moi, chay thu (van dap)\n";
    cout << "Chon: ";

    int chon;
    cin >> chon;

    if (chon == 1) {
        kiemTraNho();
    }
    else if (chon == 2) {
        kiemThuNgauNhien();
    }
    else if (chon == 3) {
        sinhBoTest();
    }
    else if (chon == 4) {
        doDac();
    }
    else if (chon == 5) {
        thuDuLieuMoi();
    }
    else {
        cout << "Lua chon khong hop le\n";
    }

    return 0;
}
