#include "../include/TaiKhoanManager.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <ctime>

TaiKhoan TaiKhoanManager::docTaiKhoan(const std::string& id) {
    std::string path = "data/user_data/" + id + ".txt";
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cout << "Khong the mo file tai khoan: " << path << "\n";
        return TaiKhoan();
    }

    std::string idFile, ten, donVi;
    long long soDu = 0;
    file >> idFile;
    file.ignore();
    std::getline(file, ten);
    file >> soDu >> donVi;
    file.close();

    return TaiKhoan(idFile, ten, soDu, donVi);
}

void TaiKhoanManager::ghiTaiKhoan(const TaiKhoan& tk) {
    std::string path = "data/user_data/" + tk.getId() + ".txt";
    std::ofstream file(path);
    if (!file.is_open()) {
        std::cout << "Khong the ghi file tai khoan!\n";
        return;
    }
    file << tk.getId() << "\n"
        << tk.getTen() << "\n"
        << tk.getSoDu() << "\n"
        << tk.getDonVi() << "\n";
    file.close();
}

void TaiKhoanManager::ghiLichSu(const std::string& id, const std::string& noiDung) {
    std::string path = "data/LSDG/" + id + ".txt";
    std::ofstream file(path, std::ios::app);
    if (!file.is_open()) {
        std::cout << "Khong the mo file lich su giao dich!\n";
        return;
    }

    time_t now = time(nullptr);
    std::tm* ltm = std::localtime(&now);
    if (!ltm) {
        std::cout << "Khong the lay thoi gian hien tai!\n";
        return;
    }

    std::ostringstream tg;
    tg << std::setfill('0')
        << std::setw(4) << (1900 + ltm->tm_year) << "-"
        << std::setw(2) << (1 + ltm->tm_mon) << "-"
        << std::setw(2) << ltm->tm_mday << " "
        << std::setw(2) << ltm->tm_hour << ":"
        << std::setw(2) << ltm->tm_min << ":"
        << std::setw(2) << ltm->tm_sec;

    file << noiDung << " | Thoi gian: " << tg.str() << "\n";
    file.close();
}
