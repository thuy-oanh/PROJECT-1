#pragma once
#include <vector>
#include <string>
#include "TheTu.h"

class TheTuManager {
private:
    std::vector<TheTu> m_vItems;

public:
    void docFile(const std::string& path);
    void ghiFile(const std::string& path);

    bool tonTaiID(const std::string& id) const;
    bool kiemTraIDHopLe(const std::string& id) const;
    TheTu* timTheTu(const std::string& id);

    void xemDanhSach() const;
    void themTaiKhoanMoi();
    void xoaTaiKhoan();
    void moKhoaTaiKhoan();
    void doiMaPin();
};
