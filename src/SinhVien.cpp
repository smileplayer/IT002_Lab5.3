#include "SinhVien.h"
#include <iostream>
#include <stdexcept>

using namespace std;

// ===== HELPER NỘI BỘ (static — không visible ngoài file) =====

/* Hàm: readLine
 * Giải thuật: Hiển thị prompt, đọc một dòng bằng getline,
 *             trim whitespace đầu và cuối chuỗi.
 * Input     : prompt — chuỗi hiển thị trước khi đọc
 * Output    : string — chuỗi đã trim
 */
static string readLine(const string& prompt)
{
    string s;
    while (true)
    {
        cout << prompt;
        getline(cin, s);
        if (!s.empty()) break;
        cout << "  [!] Vui long khong nhap chuoi trong.\n";
    }
    size_t start = 0;
    while (start < s.size() &&
           isspace(static_cast<unsigned char>(s[start])))
        ++start;
    size_t end = s.size();
    while (end > start &&
           isspace(static_cast<unsigned char>(s[end - 1])))
        --end;
    return s.substr(start, end - start);
}

/* Hàm: readInt
 * Giải thuật: Hiển thị prompt, đọc getline, parse stoi,
 *             kiểm tra val >= minVal; lặp đến khi hợp lệ.
 * Input     : prompt  — chuỗi hiển thị
 *             minVal  — giá trị tối thiểu được chấp nhận (mặc định 0)
 * Output    : int — giá trị hợp lệ >= minVal
 */
static int readInt(const string& prompt, int minVal = 0)
{
    while (true) {
        string line;
        cout << prompt;
        getline(cin, line);
        try {
            size_t pos = 0;
            int val = stoi(line, &pos);
            while (pos < line.size() &&
                   isspace(static_cast<unsigned char>(line[pos])))
                ++pos;
            if (pos == line.size() && val >= minVal) return val;
        } catch (...) {}
        cout << "  [!] Vui long nhap so nguyen >= " << minVal << ".\n";
    }
}

/* Hàm: readDouble
 * Giải thuật: Hiển thị prompt, đọc getline, parse stod,
 *             kiểm tra val trong [lo, hi]; lặp đến khi hợp lệ.
 * Input     : prompt — chuỗi hiển thị
 *             lo, hi — khoảng giá trị hợp lệ
 * Output    : double — giá trị hợp lệ trong [lo, hi]
 */
static double readDouble(const string& prompt, double lo, double hi)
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

/* Phương thức: SinhVien (constructor mặc định)
 * Giải thuật: Khởi tạo tất cả trường về giá trị rỗng/0.
 * Input     : Không có
 * Output    : Không có
 */
SinhVien::SinhVien()
    : maSV(""), hoTen(""), diaChi(""), soTinChi(0), diemTB(0.0)
{}

/* Phương thức: SinhVien (constructor có tham số)
 * Giải thuật: Khởi tạo trực tiếp qua initializer list.
 * Input     : ID, name, address — chuỗi thông tin cơ bản
 *             soTinChi — tổng số tín chỉ (>= 0)
 *             diemTB   — điểm trung bình [0, 10]
 * Output    : Không có
 */
SinhVien::SinhVien(const string& ID, const string& name, const string& address, int soTinChi, double diemTB)
    : maSV(ID), hoTen(name), diaChi(address), soTinChi(soTinChi), diemTB(diemTB) {}

// ===== NHẬP XUẤT =====

/* Phương thức: nhapBase
 * Giải thuật: Đọc lần lượt maSV, hoTen, diaChi (getline),
 *             soTinChi (readInt >= 0), diemTB (readDouble [0,10]).
 * Input     : Không có (đọc từ stdin)
 * Output    : Không có (cập nhật trực tiếp các trường)
 */
void SinhVien::nhapBase()
{
    maSV     = readLine  ("  Nhap MSSV: ");
    hoTen    = readLine  ("  Nhap ho va ten: ");
    diaChi   = readLine  ("  Nhap dia chi: ");
    soTinChi = readInt   ("  Nhap tong tin chi: ", 0);
    diemTB   = readDouble("  Nhap diem TB: ", 0.0, 10.0);
}

/* Phương thức: xuatBase
 * Giải thuật: In lần lượt các trường chung ra stdout.
 * Input     : Không có
 * Output    : Không có (in ra stdout)
 */
void SinhVien::xuatBase() const
{
    cout << "  MSSV: " << maSV      << "\n"
              << "  Ho ten: " << hoTen     << "\n"
              << "  Dia chi: " << diaChi    << "\n"
              << "  Tong tin chi: " << soTinChi  << "\n"
              << "  Diem TB: " << diemTB    << "\n";
}

// ===== GETTER =====

/* Phương thức: getDiemTB
 * Giải thuật: Trả về trường diemTB.
 * Input     : Không có
 * Output    : double — điểm trung bình
 */
double SinhVien::getDiemTB() const { return diemTB; }

/* Phương thức: getSoTinChi
 * Giải thuật: Trả về trường soTinChi.
 * Input     : Không có
 * Output    : int — tổng số tín chỉ
 */
int SinhVien::getSoTinChi() const { return soTinChi; }

/* Phương thức: getMaSV
 * Giải thuật: Trả về trường maSV.
 * Input     : Không có
 * Output    : string — mã số sinh viên
 */
string SinhVien::getMaSV()   const { return maSV;   }

/* Phương thức: getHoTen
 * Giải thuật: Trả về trường hoTen.
 * Input     : Không có
 * Output    : string — họ và tên
 */
string SinhVien::getHoTen()  const { return hoTen;  }
