#include "SVCaoDang.h"
#include <iostream>

using namespace std;

// ===== HELPER NỘI BỘ =====

/* Hàm: readDoubleSVCD
 * Giải thuật: Hiển thị prompt, đọc getline, parse stod,
 *             kiểm tra val trong [lo, hi]; lặp đến khi hợp lệ.
 * Input     : prompt — chuỗi hiển thị
 *             lo, hi — khoảng giá trị hợp lệ
 * Output    : double — giá trị hợp lệ trong [lo, hi]
 */
static double readDoubleSVCD(const string& prompt, double lo, double hi)
{
    while (true) {
        string line;
        cout << prompt;
        getline(cin, line);
        try {
            size_t pos = 0;
            double val = stod(line, &pos);
            while (pos < line.size() &&
                   isspace(static_cast<unsigned char>(line[pos])))
                ++pos;
            if (pos == line.size() && val >= lo && val <= hi) return val;
        } catch (...) {}
        cout << "  [!] Vui long nhap so thuc trong ["
                  << lo << ", " << hi << "].\n";
    }
}

// ===== THIẾT LẬP =====

/* Phương thức: SVCaoDang (constructor mặc định)
 * Giải thuật: Gọi SinhVien(), khởi tạo diemThiTN = 0.
 * Input     : Không có
 * Output    : Không có
 */
SVCaoDang::SVCaoDang() : diemThiTN(0.0) {}

// ===== NHẬP XUẤT =====

/* Phương thức: nhap
 * Giải thuật: 1. Gọi nhapBase() nhập các trường chung.
 *             2. Đọc diemThiTN trong [0, 10].
 * Input     : Không có (đọc từ stdin)
 * Output    : Không có
 */
void SVCaoDang::nhap()
{
    nhapBase();
    diemThiTN = readDoubleSVCD("  Nhap diem thi TN : ", 0.0, 10.0);
}

/* Phương thức: xuat
 * Giải thuật: In nhãn hệ "Cao dang", gọi xuatBase(),
 *             sau đó in diemThiTN.
 * Input     : Không có
 * Output    : Không có (in ra stdout)
 */
void SVCaoDang::xuat() const
{
    cout << "  He: Cao dang\n";
    xuatBase();
    cout << "  Diem thi TN: " << diemThiTN << "\n";
}

// ===== TÍNH TOÁN =====

/* Phương thức: xetTotNghiep
 * Giải thuật: Trả về true nếu thoả đồng thời 3 điều kiện:
 *             soTinChi >= 120, diemTB >= 5, diemThiTN >= 5.
 * Input     : Không có
 * Output    : bool — true nếu đủ điều kiện tốt nghiệp
 */
bool SVCaoDang::xetTotNghiep() const
{
    return (getSoTinChi() >= 120 && getDiemTB() >= 5.0 && diemThiTN >= 5.0);
}
