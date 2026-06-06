#include <iostream>
#include <vector>
#include <string>
#include <cmath>

#include "SVCaoDang.h"
#include "SVDaiHoc.h"

using namespace std;

static constexpr double EPS = 1e-9;  // ngưỡng so sánh double

// ===== HELPER NỘI BỘ =====

/* Hàm: readInt
 * Giải thuật: Hiển thị prompt, đọc getline, parse stoi,
 *             kiểm tra val >= minVal; lặp đến khi hợp lệ.
 * Input     : prompt  — chuỗi hiển thị
 *             minVal  — giá trị tối thiểu (mặc định 1)
 * Output    : int — giá trị hợp lệ >= minVal
 */
static int readInt(const string& prompt, int minVal = 1)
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

/* Hàm: inDuongKe
 * Giải thuật: In n ký tự c liên tiếp rồi xuống dòng.
 * Input     : c — ký tự kẻ (mặc định '-')
 *             n — số lần lặp  (mặc định 50)
 * Output    : Không có (in ra stdout)
 */
static void inDuongKe(char c = '-', int n = 50)
{
    for (int i = 0; i < n; ++i) cout << c;
    cout << "\n";
}

// ===== KHAI BÁO TIẾN =====
static void nhap(vector<SinhVien*>& ds);
static void xuat(const vector<SinhVien*>& ds);
static void xuatTotNghiep(const vector<SinhVien*>& ds, bool duDK);
static void xuatDiemTBMax(const vector<SinhVien*>& ds, int loai);
static void xuatSoSVKoTotNghiep(const vector<SinhVien*>& ds);
static void giaiPhong(vector<SinhVien*>& ds);

// ===== MAIN =====

int main()
{
    vector<SinhVien*> ds;

    inDuongKe('=', 50);
    cout << "  QUAN LY SINH VIEN - TRUONG DH CNTT TP.HCM\n";
    inDuongKe('=', 50);

    nhap(ds);

    inDuongKe(); cout << "DANH SACH SINH VIEN:\n";
    inDuongKe();
    xuat(ds);

    inDuongKe(); cout << "SINH VIEN DU DIEU KIEN TOT NGHIEP:\n";
    inDuongKe();
    xuatTotNghiep(ds, true);

    inDuongKe(); cout << "SINH VIEN KHONG DU DIEU KIEN TOT NGHIEP:\n";
    inDuongKe();
    xuatTotNghiep(ds, false);

    inDuongKe(); cout << "SINH VIEN DAI HOC CO DIEM TB CAO NHAT:\n";
    inDuongKe();
    xuatDiemTBMax(ds, 2);

    inDuongKe(); cout << "SINH VIEN CAO DANG CO DIEM TB CAO NHAT:\n";
    inDuongKe();
    xuatDiemTBMax(ds, 1);

    inDuongKe(); cout << "SO LUONG SV KHONG DU DIEU KIEN TOT NGHIEP:\n";
    inDuongKe();
    xuatSoSVKoTotNghiep(ds);

    giaiPhong(ds);
    return 0;
}

// ===== CÀI ĐẶT CÁC HÀM =====

/* Hàm: nhap
 * Giải thuật: 1. Đọc n (readInt >= 1).
 *             2. Với mỗi sinh viên: validate choice {1,2},
 *                cấp phát đối tượng đúng loại, gọi nhap().
 * Input     : ds — vector con trỏ SinhVien (rỗng ban đầu)
 * Output    : Không có (ds được điền)
 */
static void nhap(vector<SinhVien*>& ds)
{
    int n = readInt("Nhap so sinh vien (>= 1): ", 1);
    ds.reserve(static_cast<size_t>(n));

    for (int i = 0; i < n; ++i) {
        cout << "\n--- Sinh vien thu " << i + 1 << " ---\n";

        int choice = 0;
        while (choice != 1 && choice != 2) {
            string line;
            cout << "  Chon he: Cao dang (1) / Dai hoc (2): ";
            getline(cin, line);
            try {
                size_t pos = 0;
                int v = stoi(line, &pos);
                while (pos < line.size() &&
                       isspace(static_cast<unsigned char>(line[pos])))
                    ++pos;
                if (pos == line.size() && (v == 1 || v == 2)) choice = v;
                else cout << "  [!] Chi nhap 1 hoac 2.\n";
            } catch (...) {
                cout << "  [!] Chi nhap 1 hoac 2.\n";
            }
        }

        SinhVien* sv = (choice == 2)
                       ? static_cast<SinhVien*>(new SVDaiHoc)
                       : static_cast<SinhVien*>(new SVCaoDang);
        sv->nhap();
        ds.push_back(sv);
    }
}

/* Hàm: xuat
 * Giải thuật: Duyệt ds, in STT và gọi xuat() từng phần tử.
 *             Thông báo nếu ds rỗng.
 * Input     : ds — danh sách sinh viên (const)
 * Output    : Không có (in ra stdout)
 */
static void xuat(const vector<SinhVien*>& ds)
{
    if (ds.empty()) { cout << "  (Danh sach rong)\n"; return; }
    for (size_t i = 0; i < ds.size(); ++i) {
        cout << "STT " << i + 1 << ":\n";
        ds[i]->xuat();
    }
}

/* Hàm: xuatTotNghiep
 * Giải thuật: Duyệt ds, in sinh viên có xetTotNghiep() == duDK.
 *             Thông báo nếu không tìm được ai.
 * Input     : ds    — danh sách sinh viên (const)
 *             duDK  — true: in SV đủ TN / false: in SV không đủ
 * Output    : Không có (in ra stdout)
 */
static void xuatTotNghiep(const vector<SinhVien*>& ds, bool duDK)
{
    if (ds.empty()) { cout << "  (Danh sach rong)\n"; return; }
    bool found = false;
    for (size_t i = 0; i < ds.size(); ++i)
    {
        if (ds[i]->xetTotNghiep() == duDK)
        {
            cout << "STT " << i + 1 << ":\n";
            ds[i]->xuat();
            found = true;
        }
    }
    if (!found) cout << "  (Khong co sinh vien nao)\n";
}

/* Hàm: xuatDiemTBMax
 * Giải thuật: 1. Duyệt tìm maxTB trong đúng loại (sentinel -1).
 *             2. Nếu không có SV thuộc loại: thông báo, return.
 *             3. Duyệt lại, in những SV cùng loại có
 *                |diemTB - maxTB| < EPS (tránh == với double).
 * Input     : ds   — danh sách sinh viên (const)
 *             loai — 1: Cao đẳng / 2: Đại học
 * Output    : Không có (in ra stdout)
 */
static void xuatDiemTBMax(const vector<SinhVien*>& ds, int loai)
{
    if (ds.empty()) { cout << "  (Danh sach rong)\n"; return; }

    double maxTB = -1.0;
    for (const SinhVien* sv : ds)
        if (sv->getLoai() == loai && sv->getDiemTB() > maxTB)
            maxTB = sv->getDiemTB();

    if (maxTB < 0.0) {
        cout << "  (Khong co sinh vien thuoc loai nay)\n";
        return;
    }

    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i]->getLoai() == loai &&
            abs(ds[i]->getDiemTB() - maxTB) < EPS)
        {
            cout << "STT " << i + 1 << ":\n";
            ds[i]->xuat();
        }
    }
}

/* Hàm: xuatSoSVKoTotNghiep
 * Giải thuật: Đếm riêng SV Cao đẳng (loai==1) và Đại học (loai==2)
 *             không qua xetTotNghiep(), rồi in kết quả.
 * Input     : ds — danh sách sinh viên (const)
 * Output    : Không có (in ra stdout)
 */
static void xuatSoSVKoTotNghiep(const vector<SinhVien*>& ds)
{
    if (ds.empty()) { cout << "  (Danh sach rong)\n"; return; }

    int demCD = 0, demDH = 0;
    for (const SinhVien* sv : ds)
    {
        if (!sv->xetTotNghiep())
        {
            if (sv->getLoai() == 1) ++demCD;
            else ++demDH;
        }
    }
    cout << "  Cao dang khong du dk TN: " << demCD << " sinh vien\n"
              << "  Dai hoc  khong du dk TN: " << demDH << " sinh vien\n";
}

/* Hàm: giaiPhong
 * Giải thuật: delete từng con trỏ trong ds, sau đó clear vector.
 *             Tránh memory leak vì SinhVien* trỏ đến derived object.
 * Input     : ds — vector con trỏ cần giải phóng
 * Output    : Không có (ds rỗng sau khi trả về)
 */
static void giaiPhong(vector<SinhVien*>& ds)
{
    for (SinhVien* sv : ds) delete sv;
    ds.clear();
}
