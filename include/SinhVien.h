#ifndef SINHVIEN_H
#define SINHVIEN_H

#include <string>

class SinhVien {
private:
    std::string maSV;
    std::string hoTen;
    std::string diaChi;
    int soTinChi;
    double diemTB;

protected:
    void nhapBase(); // nhập các trường chung — gọi từ derived::nhap()
    void xuatBase() const; // xuất các trường chung — gọi từ derived::xuat()

public:
    // ── Constructors / Destructor ──────────────────────────
    SinhVien();
    SinhVien(const std::string& ID, const std::string& name, const std::string& address, int soTinChi, double diemTB);

    virtual ~SinhVien() = default; // bắt buộc: delete qua base*

    // ── Giao diện thuần ảo ─a  ───────────────────────────────
    virtual void nhap() = 0;
    virtual void xuat() const = 0;
    virtual bool xetTotNghiep() const = 0;
    virtual int  getLoai() const = 0;  // 1=CaoDang, 2=DaiHoc

    // ── Getter ────────────────────────────────────────────
    double getDiemTB() const; // trả về điểm trung bình
    int getSoTinChi() const; // trả về tổng số tín chỉ
    std::string getMaSV() const; // trả về mã số sinh viên
    std::string getHoTen() const; // trả về họ tên

};

#endif
