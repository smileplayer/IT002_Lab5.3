#ifndef SVCAODANG_H
#define SVCAODANG_H

#include "SinhVien.h"

class SVCaoDang : public SinhVien {
private:
    double diemThiTN; // điểm thi tốt nghiệp [0, 10]

public:
    SVCaoDang(); // khởi tạo diemThiTN = 0

    void nhap() override; // nhập thêm diemThiTN
    void xuat() const override; // in tiêu đề "Cao dang" + base + diemThiTN
    bool xetTotNghiep() const override; // kiểm tra 3 điều kiện CD
    int  getLoai() const override { return 1; } // 1 = Cao đẳng
};

#endif
