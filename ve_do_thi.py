#!/usr/bin/env python3
"""Ve do thi tu results/solieu_tonghop.csv (do bang de1_min.cpp, lua chon 4).

Cach dung:   python3 ve_do_thi.py [thu_muc_results]   (mac dinh: results)
Dau ra (thu muc graphs/), tung giai thuat = thang tuyen tinh, so sanh (sosanh_*) = thang log kem ghi chu:
  <giaithuat>_time.png, <giaithuat>_ops.png   moi giai thuat 1 do thi + duong ly thuyet c*f(n)
  sosanh_1D_time.png / _ops.png, sosanh_2D_time.png / _ops.png   so sanh cac giai thuat
Duong ly thuyet: c duoc fit bang trung vi cua y / f(n) (khong cho duong cong ve ngau nhien).
Yeu cau: pip install pandas matplotlib numpy
"""
import os, sys
import numpy as np
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

RES = sys.argv[1] if len(sys.argv) > 1 else "results"
OUT = "graphs"
os.makedirs(OUT, exist_ok=True)

df = pd.read_csv(os.path.join(RES, "solieu_tonghop.csv"))

# f(n) ly thuyet; voi 2D, n la canh ma tran vuong (m = n)
THEORY = {
    "vetCan_n3":         (lambda n: n**3,            "O(n^3)"),
    "vetCanTienTo_n2":   (lambda n: n**2,            "O(n^2)"),
    "chiaDeTri_nlogn":   (lambda n: n*np.log2(n),    "O(n log n)"),
    "quyHoachDong_n":    (lambda n: n,               "O(n)"),
    "vetCan2D_n4":       (lambda n: n**4,            "O(m^2 n^2) = O(n^4)"),
    "quyHoachDong2D_n3": (lambda n: n**3,            "O(m^2 n) = O(n^3)"),
}
D1 = ["vetCan_n3", "vetCanTienTo_n2", "chiaDeTri_nlogn", "quyHoachDong_n"]
D2 = ["vetCan2D_n4", "quyHoachDong2D_n3"]
LOAI = {"ngaunhien": ("o", "ngẫu nhiên / random"), "toanam": ("s", "toàn âm / all negative")}
MIN_MS = 0.01   # thoi gian < 0.01 ms bi nhieu do dong ho -> khong dung de fit

def fit_c(n, y, f, mask=None):
    n, y = np.asarray(n, float), np.asarray(y, float)
    ok = y > 0
    if mask is not None:
        ok &= mask
    if ok.sum() == 0:
        return None
    return float(np.median(y[ok] / f(n[ok])))

def one_graph(gt, col, dcol, ylabel, fname, title, log=True):
    f, label = THEORY[gt]
    d = df[df.giaithuat == gt]
    fig, ax = plt.subplots(figsize=(7, 5))
    # Hai loai du lieu cho gia tri gan nhau -> diem to (xanh) ve duoi, diem nho (cam) ve tren
    STYLE = {"ngaunhien": dict(ms=11, mfc="none", mew=2, zorder=2),
             "toanam": dict(ms=5, zorder=3)}
    for loai, (mk, lb) in LOAI.items():
        s = d[d.loai == loai].sort_values("n")
        if s.empty:
            continue
        ax.errorbar(s.n, s[col], yerr=s[dcol], fmt=mk, capsize=3, label=lb, **STYLE[loai])
    s = d.sort_values("n")
    mask = (s[col] >= MIN_MS).values if col == "tb_ms" else None
    c = fit_c(s.n, s[col], f, mask)
    if c is not None:
        nn = np.geomspace(s.n.min(), s.n.max(), 200) if log else np.linspace(s.n.min(), s.n.max(), 400)
        ax.plot(nn, c * f(nn), "-", color="gray", label=f"lý thuyết / theory: c·{label}, c={c:.3g}")
    if log:
        ax.set_xscale("log"); ax.set_yscale("log")
    xl = "n" if "2D" not in gt else "n (ma trận n × n / n×n matrix)"
    sc = "log" if log else "tuyến tính / linear"
    ax.set_xlabel(f"{xl}  [{sc}]")
    ax.set_ylabel(f"{ylabel}  [{sc}]")
    ax.set_title(f"{title}: {gt}")
    ax.grid(True, which="both", alpha=0.3); ax.legend()
    fig.tight_layout(); fig.savefig(os.path.join(OUT, fname), dpi=150); plt.close(fig)

def compare(group, col, ylabel, fname, title, log=True):
    fig, ax = plt.subplots(figsize=(8, 5.5))
    for gt in group:
        f, label = THEORY[gt]
        d = df[(df.giaithuat == gt) & (df.loai == "ngaunhien")].sort_values("n")
        if d.empty:
            continue
        ln, = ax.plot(d.n, d[col], "o-", label=f"{gt}")
        mask = (d[col] >= MIN_MS).values if col == "tb_ms" else None
        c = fit_c(d.n, d[col], f, mask)
        if c is not None:
            nn = np.geomspace(d.n.min(), d.n.max(), 100)
            ax.plot(nn, c * f(nn), "--", color=ln.get_color(), alpha=0.6)
    if log:
        ax.set_xscale("log"); ax.set_yscale("log")
    ax.set_xlabel("n  [log]"); ax.set_ylabel(ylabel + "  [log]")
    ax.set_title(title + "  (nét đứt = lý thuyết / dashed = theory)")
    ax.grid(True, which="both", alpha=0.3); ax.legend()
    if log:   # ghi chu bat buoc tren do thi log
        fig.text(0.5, 0.012,
                 "⚠ THANG LOG–LOG / LOG–LOG SCALE: mỗi vạch = ×10. Đường thẳng ≠ tuyến tính! "
                 "Độ dốc = số mũ (dốc 3 → n³).",
                 ha="center", va="bottom", fontsize=9, fontweight="bold",
                 bbox=dict(boxstyle="round", fc="#fff3b0", ec="#d9a400"))
    fig.tight_layout(rect=(0, 0.06 if log else 0, 1, 1))
    fig.savefig(os.path.join(OUT, fname), dpi=150); plt.close(fig)

# Do thi tung giai thuat: thang TUYEN TINH. Do thi so sanh: thang LOG (kem ghi chu).
for gt in D1 + D2:
    if gt not in set(df.giaithuat):
        print("Thieu du lieu:", gt); continue
    one_graph(gt, "tb_ms", "dlc_ms", "thời gian / time (ms)", f"{gt}_time.png", "Thời gian / Time", log=False)
    one_graph(gt, "tb_sopheptoan", "dlc_sopheptoan", "số phép toán / operations", f"{gt}_ops.png", "Phép toán / Operations", log=False)
compare(D1, "tb_ms", "thời gian / time (ms)", "sosanh_1D_time.png", "So sánh 1D", True)
compare(D1, "tb_sopheptoan", "số phép toán / operations", "sosanh_1D_ops.png", "So sánh 1D", True)
compare(D2, "tb_ms", "thời gian / time (ms)", "sosanh_2D_time.png", "So sánh 2D", True)
compare(D2, "tb_sopheptoan", "số phép toán / operations", "sosanh_2D_ops.png", "So sánh 2D", True)
print("Xong. Xem thu muc", OUT)
