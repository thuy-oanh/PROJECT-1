#include "../include/TaiKhoan.h"

TaiKhoan::TaiKhoan(const std::string& id, const std::string& ten, long long soDu, const std::string& donVi)
    : m_strId(id), m_strTen(ten), m_llSoDu(soDu), m_strDonVi(donVi) {
}

void TaiKhoan::napTien(long long soTien) {
    m_llSoDu += soTien;
}

bool TaiKhoan::rutTien(long long soTien) {
    if (soTien > m_llSoDu) return false;
    m_llSoDu -= soTien;
    return true;
}

long long TaiKhoan::getSoDu() const { 
    return m_llSoDu; 
}

std::string TaiKhoan::getTen() const { 
    return m_strTen; 
}

std::string TaiKhoan::getId() const { 
    return m_strId; 
}

std::string TaiKhoan::getDonVi() const { 
    return m_strDonVi; 
}
