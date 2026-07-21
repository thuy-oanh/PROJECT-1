#include "../include/TheTuManager.h"
#include <fstream>
#include <iostream>
#include <cstdio>
#include <algorithm>
#include <sstream>

void TheTuManager::docFile(const std::string& path) {
    m_vItems.clear();
    std::ifstream file(path);
    if (!file.is_open()) {
        std::cout << "Khong the mo file TheTu: " << path << "\n";
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string id, pin, status;
        iss >> id >> pin >> status;

        if (id.empty() || pin.empty()) continue;

        bool locked = false;
        if (!status.empty()) {
            locked = (status == "locked" || status == "1" || status == "true");
        }

        m_vItems.push_back(TheTu(id, pin, locked));
    }

    file.close();
}

void TheTuManager::ghiFile(const std::string& path) {
    std::ofstream file(path);
    if (!file.is_open()) return;
    
    for (const auto& card : m_vItems) {
        // Ghi thêm trạng thái hoạt động ra file để hàm đọc có dữ liệu nhận vào
        std::string statusStr = card.isLocked() ? "locked" : "active";
        file << card.getId() << " " << card.getPin() << " " << statusStr << "\n";
    }
    file.close();
}

bool TheTuManager::tonTaiID(const std::string& id) const {
    for (const auto& card : m_vItems)
        if (card.getId() == id) return true;
    return false;
}

bool TheTuManager::kiemTraIDHopLe(const std::string& id) const {
    if (id.size() != 14) return false;
    for (char c : id) if (!isdigit(c)) return false;
    return true;
}

TheTu* TheTuManager::timTheTu(const std::string& id) {
    for (auto& card : m_vItems)
        if (card.getId() == id) return &card;
    return nullptr;
}

void TheTuManager::xemDanhSach() const {
    std::cout << "\n************** DANH SACH THE TU **************\n";
    int i = 1;
    for (const auto& card : m_vItems)
        std::cout << i++ << ". ID: " << card.getId()
        << " | PIN: " << card.getPin()
        << " | Locked: " << (card.isLocked() ? "Yes" : "No") << "\n";
}

void TheTuManager::themTaiKhoanMoi() {
    std::string id;
    while (true) {
        std::cout << "Nhap ID moi (14 chu so): ";
        std::cin >> id;
        if (!kiemTraIDHopLe(id)) { std::cout << ">> ID khong hop le!\n"; continue; }
        if (tonTaiID(id)) { std::cout << ">> ID da ton tai!\n"; continue; }
        break;
    }

    TheTu card(id, "123456", false);
    m_vItems.push_back(card);
    ghiFile("data/TheTu.txt");

    std::string pathUser = "data/user_data/" + id + ".txt";
    std::ofstream fUser(pathUser);
    std::string ten;
    long long soDu;
    std::cout << "Nhap ten chu tai khoan: ";
    std::cin.ignore();
    getline(std::cin, ten);
    std::cout << "Nhap so du ban dau: ";
    std::cin >> soDu;
    fUser << id << "\n" << ten << "\n" << soDu << "\nVND\n";
    fUser.close();

    std::ofstream("data/LSDG/" + id + ".txt").close();
    std::cout << "Them tai khoan moi thanh cong!\n";
}

void TheTuManager::xoaTaiKhoan() {
    std::string id;
    std::cout << "Nhap ID can xoa: ";
    std::cin >> id;
    auto it = std::remove_if(m_vItems.begin(), m_vItems.end(),
        [&](const TheTu& t) { return t.getId() == id; });
    if (it == m_vItems.end()) {
        std::cout << "Khong tim thay ID nay!\n";
        return;
    }

    m_vItems.erase(it, m_vItems.end());
    ghiFile("data/TheTu.txt");

    std::remove(("data/user_data/" + id + ".txt").c_str());
    std::remove(("data/LSDG/" + id + ".txt").c_str());
    std::cout << "Da xoa tai khoan!\n";
}

void TheTuManager::moKhoaTaiKhoan() {
    std::string id;
    std::cout << "Nhap ID can mo khoa: ";
    std::cin >> id;
    TheTu* card = timTheTu(id);
    if (!card) { std::cout << "Khong tim thay ID nay!\n"; return; }
    if (!card->isLocked()) { std::cout << "Tai khoan chua bi khoa!\n"; return; }
    card->setLocked(false);
    ghiFile("data/TheTu.txt");
    std::cout << "Da mo khoa tai khoan!\n";
}

void TheTuManager::doiMaPin() {
    std::string id;
    std::cout << "Nhap ID can doi ma PIN: ";
    std::cin >> id;
    TheTu* card = timTheTu(id);
    if (!card) { std::cout << "Khong tim thay ID nay!\n"; return; }

    std::string pinCu, pinMoi, xacNhan;
    std::cout << "Nhap ma PIN cu: ";
    std::cin >> pinCu;
    if (pinCu != card->getPin()) { std::cout << "Sai ma PIN cu!\n"; return; }

    while (true) {
        std::cout << "Nhap ma PIN moi (6 chu so): ";
        std::cin >> pinMoi;
        if (pinMoi.size() != 6 || pinMoi.find_first_not_of("0123456789") != std::string::npos) {
            std::cout << "Ma PIN khong hop le!\n";
            continue;
        }
        std::cout << "Nhap lai ma PIN moi: ";
        std::cin >> xacNhan;
        if (xacNhan != pinMoi) {
            std::cout << "Nhap lai khong khop!\n";
            continue;
        }
        break;
    }

    card->setPin(pinMoi);
    ghiFile("data/TheTu.txt");
    std::cout << "Doi ma PIN thanh cong!\n";
}
