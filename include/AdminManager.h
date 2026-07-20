#pragma once
#include <vector>
#include <string>
#include "Admin.h"

class AdminManager {
private:
    std::vector<Admin> m_vItems;

public:
    void docFileAdmin(const std::string& path);
    bool dangNhap();
};

