#include "../include/AdminManager.h"
#include <fstream>
#include <iostream>
#include <conio.h>

void AdminManager::docFileAdmin(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cout << "Khong the mo file admin: " << path << "\n";
        return;
    }

    std::string user, pass;
    while (file >> user >> pass)
        m_vItems.push_back(Admin(user, pass));

    file.close();
}

static std::string nhapMatKhauAn() {
    std::string pass;
    char ch;
    while (true) {
        ch = _getch();
        if (ch == 13) break;
        if (ch == 8) {
            if (!pass.empty()) {
                std::cout << "\b \b";
                pass.pop_back();
            }
        }
        else {
            pass.push_back(ch);
            std::cout << '*';
        }
    }
    std::cout << '\n';
    return pass;
}

bool AdminManager::dangNhap() {
    std::string strUser, strPass;
    std::cout << "\n********** DANG NHAP ADMIN **********\n";
    std::cout << "User: ";
    std::cin >> strUser;
    std::cout << "Mat khau: ";
    strPass = nhapMatKhauAn();

    for (auto& admin : m_vItems) {
        if (admin.getUser() == strUser && admin.getPassword() == strPass) {
            std::cout << "Dang nhap thanh cong!\n";
            return true;
        }
    }

    std::cout << "Sai tai khoan hoac mat khau!\n";
    return false;
}
