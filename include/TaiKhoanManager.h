#pragma once
#include <string>
#include "TaiKhoan.h"

class TaiKhoanManager {
public:
    TaiKhoan docTaiKhoan(const std::string& id);
    void ghiTaiKhoan(const TaiKhoan& tk);
    void ghiLichSu(const std::string& id, const std::string& noiDung);
};
