# Đề 1 – Dãy con có tổng lớn nhất (1D) và hình chữ nhật con có tổng lớn nhất (2D)

Môn: Phân tích và Thiết kế Thuật toán – Nhóm 12 

Danh sách thành viên:

- Võ Hùng Thịnh — MSSV: 2551010220
- Nguyễn Minh Quốc — MSSV: 2551010193
- Trần Đức Tiến — MSSV: 2551010231

Thư mục này chứa mã nguồn C++, bộ test, số liệu đo thô, đồ thị và script vẽ đồ thị.

## 1. Cấu trúc thư mục

```
BaiTapLonAlgori/
├── BaiTap.h                  khai báo chung (struct kết quả, các hàm)
├── main.cpp                  menu chọn chức năng
├── VetCan.cpp                1D, vét cạn
├── VetCanTienTo.cpp          1D, vét cạn dùng tổng tiền tố
├── ChiaDeTri.cpp             1D, chia để trị
├── QuyHoachDong.cpp          1D, quy hoạch động (Kadane)
├── VetCan2D.cpp              2D, vét cạn
├── QuyHoachDong2D.cpp        2D, Kadane trên tổng cột
├── KiemThu.cpp               kiểm thử tính đúng (chức năng 1, 2, 5)
├── DuLieu.cpp                sinh và đọc bộ test (chức năng 3)
├── DoDac.cpp                 đo thời gian và số phép toán (chức năng 4)
├── BaiTapLon.sln             solution Visual Studio
├── BaiTapLon.vcxproj(.filters)
├── ve_do_thi.py              script vẽ đồ thị từ số liệu thô
├── specs.txt                 cấu hình máy đo
├── README.md                 tệp này
├── tests/             bộ test đã sinh sẵn (do chức năng 3 tạo ra)
├── results/           số liệu đo (do chức năng 4 tạo ra)
│   ├── solieu_tho.csv       mỗi dòng là một lần chạy
│   └── solieu_tonghop.csv   trung bình và độ lệch chuẩn theo từng (giải thuật, n, loại dữ liệu)
└── graphs/            đồ thị PNG (do ve_do_thi.py tạo ra)
```

## 2. Các giải thuật

| Tên hàm | Bài toán | Độ phức tạp thời gian |
|---|---|---|
| `vetCan` | 1D, vét cạn | O(n³) |
| `vetCanTienTo` | 1D, vét cạn dùng tổng tiền tố | O(n²) |
| `chiaDeTri` | 1D, chia để trị | O(n log n) |
| `quyHoachDong` | 1D, quy hoạch động (Kadane) | O(n) |
| `vetCan2D` | 2D (ma trận m × n), vét cạn dùng tổng tiền tố 2D | O(m²n²) |
| `quyHoachDong2D` | 2D, cố định hai hàng rồi chạy Kadane trên tổng cột | O(m²n) |

Vị trí trả về được đánh số từ 1 như đề bài. Khi có nhiều đáp án cùng tổng, các giải thuật có thể trả về vị trí khác nhau (chương trình kiểm thử so sánh cả tổng lẫn vị trí trên các test có đáp án duy nhất).

## 3. Biên dịch và chạy

### Visual Studio (Windows)

Yêu cầu: Visual Studio có workload "Desktop development with C++". Project dùng Platform Toolset v145; nếu máy dùng bản Visual Studio cũ hơn, Visual Studio sẽ hỏi chuyển (Retarget) sang toolset có sẵn, chọn OK.

1. Mở `BaiTapLon.sln`.
2. Đổi cấu hình từ **Debug** sang **Release** (bắt buộc khi đo đạc, bản Debug chậm hơn nhiều lần).
3. Nhấn **Ctrl + F5** (Start Without Debugging) để biên dịch và chạy.

Khi chạy từ Visual Studio, chương trình đọc/ghi `tests/` và `results/` trong thư mục chứa `BaiTapLon.sln`.

### g++ (Linux, cách đã dùng để đo số liệu trong `results/`)

```
mkdir -p tests results
g++ -O2 -o bai *.cpp
./bai
```

### Menu

Chương trình hiện menu, nhập số rồi nhấn Enter (mỗi lần chạy thực hiện một chức năng):

| Chọn | Chức năng |
|---|---|
| 1 | Chạy bộ test nhỏ có đáp án biết trước, in `[DUNG]` hoặc `[SAI]` |
| 2 | Kiểm thử ngẫu nhiên (2000 mảng 1D và 500 ma trận 2D), so khớp các giải thuật với vét cạn |
| 3 | Sinh bộ test vào thư mục `tests/` |
| 4 | Đo đạc, ghi kết quả vào `results/` |
| 5 | Nhập dữ liệu mới từ bàn phím và chạy tất cả giải thuật |

Thứ tự khuyến nghị: 1, 2, 3, 4, rồi vẽ đồ thị (mục 5).

Lưu ý: hàm `rand()` của Visual Studio sinh dãy số khác với g++, nên chức năng 3 chạy trong Visual Studio sẽ tạo tệp test khác với tệp đã dùng để đo. Muốn có lại đúng số liệu, dùng bộ test có sẵn trong thư mục `tests/`.

## 4. Định dạng tệp

### Tệp test (`tests/`)

Tên tệp: `1d_n<n>_<loai>_<bo>.txt` và `2d_n<n>_<loai>_<bo>.txt`, trong đó `<loai>` là `ngaunhien` hoặc `toanam`, `<bo>` là số thứ tự bộ dữ liệu từ 0 đến 4.

- Tệp 1D: dòng 1 là `n`; dòng 2 là `n` số nguyên cách nhau bởi dấu cách.
- Tệp 2D: dòng 1 là `soHang soCot`; sau đó mỗi dòng là một hàng của ma trận.

### Kích thước và loại dữ liệu

- 1D: n = 10, 20, 50, 100, 200, 300, 500, 700, 1000, 2000, 5000, 10000, 20000, 50000, 100000, 200000, 500000, 1000000 (18 mức).
- 2D: ma trận vuông n × n, n = 10, 20, 30, 50, 70, 100, 150, 200, 300, 500, 700, 1000 (12 mức).
- Mỗi mức có 5 bộ dữ liệu cho mỗi loại dữ liệu:
  - `ngaunhien`: số nguyên trong [-1000, 1000], gồm cả âm và dương.
  - `toanam`: số nguyên trong [-1000, -1] (trường hợp biên: đáp án là phần tử lớn nhất).
- Seed cố định cho từng tệp (hàm `hatGiong` trong `DuLieu.cpp`), nên chạy lại chức năng 3 sẽ sinh đúng các tệp cũ.
- Giải thuật chậm chỉ chạy đến n tối đa: `vetCan` n ≤ 1000, `vetCanTienTo` n ≤ 20000, `vetCan2D` n ≤ 200 (xem `N_TOI_DA` trong `DoDac.cpp`).

### Số liệu đo (`results/`)

`solieu_tho.csv`: `giaithuat,n,loai,bo,lan,thoigian_ms,sopheptoan,tong`

`solieu_tonghop.csv`: `giaithuat,n,loai,tb_ms,dlc_ms,tb_sopheptoan,dlc_sopheptoan,solan`

Mỗi (giải thuật, n, loại) được chạy 25 lần (5 bộ × 5 lần). `tb` là trung bình, `dlc` là độ lệch chuẩn mẫu. Thời gian đo bằng `std::chrono::steady_clock`, không tính thời gian đọc tệp. Số phép toán đếm các phép cộng và so sánh cơ bản qua biến `soPhepToan`.

## 5. Vẽ đồ thị

Yêu cầu: Python 3 với `pandas`, `matplotlib`, `numpy` (Fedora: `sudo dnf install python3-pandas python3-matplotlib python3-numpy`).

```
python3 ve_do_thi.py
```

Script đọc số liệu thô `results/solieu_tho.csv`, tự tính trung bình và độ lệch chuẩn, rồi tạo 16 ảnh trong `graphs/`:

- Mỗi giải thuật có 2 đồ thị riêng (thời gian và số phép toán), thang tuyến tính, có vẽ chồng đường lý thuyết c·f(n). Hằng số c được fit bằng trung vị của y / f(n).
- 4 đồ thị so sánh (`sosanh_1D_*`, `sosanh_2D_*`), thang log–log.

## 6. Môi trường đo

- Máy: AMD Ryzen 7 PRO 4750U (8 nhân / 16 luồng), RAM 29 GiB, Fedora Linux.
- Trình biên dịch: g++ (GCC) 16.2.1 (Red Hat 16.2.1-3), cờ `-O2`. Ngôn ngữ: C++.
- Điều kiện đo: máy ảo đã tắt / laptop có cắm sạc
- Thời gian đo ngắn (dưới khoảng 0,01 ms) chịu nhiễu của đồng hồ, nên không dùng khi fit đường lý thuyết.
