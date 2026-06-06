#include "SVDaiHoc.h"
#include <iostream>

using namespace std;

// ===== HELPER NỘI BỘ =====

/* Hàm: readLineDH
 * Giải thuật: Hiển thị prompt, đọc getline,
 *             trim whitespace đầu và cuối.
 * Input     : prompt — chuỗi hiển thị
 * Output    : string — chuỗi đã trim
 */
static string readLineDH(const string& prompt)
{
    string s;
    cout << prompt;
    getline(cin, s);
    size_t start = 0;
    while (start < s.size() && isspace(static_cast<unsigned char>(s[start])))
        ++start;
    size_t end = s.size();
    while (end > start &&
           isspace(static_cast<unsigned char>(s[end - 1])))
        --end;
    return s.substr(start, end - start);
}

/* Hàm: readDoubleDH
 * Giải thuật: Hiển thị prompt, đọc getline, parse stod,
 *             kiểm tra val trong [lo, hi]; lặp đến khi hợp lệ.
 * Input     : prompt — chuỗi hiển thị
 *             lo, hi — khoảng giá trị hợp lệ
 * Output    : double — giá trị hợp lệ trong [lo, hi]
 */
static double readDoubleDH(const string& prompt, double lo, double hi)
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

/* Phương thức: SVDaiHoc (constructor mặc định)
 * Giải thuật: Gọi SinhVien(), khởi tạo tenLuanVan="" và diemLuanVan=0.
 * Input     : Không có
 * Output    : Không có
 */
SVDaiHoc::SVDaiHoc() : tenLuanVan(""), diemLuanVan(0.0) {}

// ===== NHẬP XUẤT =====

/* Phương thức: nhap
 * Giải thuật: 1. Gọi nhapBase() nhập các trường chung.
 *             2. Đọc tenLuanVan (getline, trim).
 *             3. Đọc diemLuanVan trong [0, 10].
 * Input     : Không có (đọc từ stdin)
 * Output    : Không có
 */
void SVDaiHoc::nhap()
{
    nhapBase();
    tenLuanVan  = readLineDH ("  Nhap ten luan van: ");
    diemLuanVan = readDoubleDH("  Nhap diem luan van: ", 0.0, 10.0);
}

/* Phương thức: xuat
 * Giải thuật: In nhãn hệ "Dai hoc", gọi xuatBase(),
 *             sau đó in tenLuanVan và diemLuanVan.
 * Input     : Không có
 * Output    : Không có (in ra stdout)
 */
void SVDaiHoc::xuat() const
{
    cout << "  He: Dai hoc\n";
    xuatBase();
    cout << "  Ten luan van: " << tenLuanVan  << "\n"
              << "  Diem luan van : " << diemLuanVan << "\n";
}

// ===== TÍNH TOÁN =====

/* Phương thức: xetTotNghiep
 * Giải thuật: Trả về true nếu thoả đồng thời 3 điều kiện:
 *             soTinChi >= 170, diemTB >= 5, diemLuanVan >= 5.
 * Input     : Không có
 * Output    : bool — true nếu đủ điều kiện tốt nghiệp
 */
bool SVDaiHoc::xetTotNghiep() const
{
    return (getSoTinChi() >= 170 && getDiemTB() >= 5.0 && diemLuanVan >= 5.0);
}
