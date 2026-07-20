#pragma once
#include <string>

class TaiKhoan {
private:
    std::string m_strId;
    std::string m_strTen;
    long long m_llSoDu;
    std::string m_strDonVi;

public:
    TaiKhoan(const std::string& id = "",
        const std::string& ten = "",
        long long soDu = 0,
        const std::string& donVi = "VND");

    void napTien(long long soTien);
    bool rutTien(long long soTien);

    std::string getId() const;
    std::string getTen() const;
    long long getSoDu() const;
    std::string getDonVi() const;
};
