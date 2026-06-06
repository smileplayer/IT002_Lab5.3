#ifndef SVDAIHOC_H
#define SVDAIHOC_H

#include "SinhVien.h"
#include <string>

class SVDaiHoc : public SinhVien {
private:
    std::string tenLuanVan;  // tên đề tài luận văn
    double diemLuanVan;   // điểm bảo vệ luận văn [0, 10]

public:
    SVDaiHoc(); // khởi tạo tenLuanVan="", diemLuanVan=0

    void nhap() override; // nhập thêm tenLuanVan, diemLuanVan
    void xuat() const override; // in tiêu đề "Dai hoc" + base + luan van
    bool xetTotNghiep() const override; // kiểm tra 3 điều kiện DH
    int  getLoai() const override { return 2; } // 2 = Đại học
};

#endif
