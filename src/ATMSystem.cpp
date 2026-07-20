#include "../include/ATMSystem.h"
#include <iostream>
#include <string>
#include <conio.h>
#include <limits>
#include <fstream>
#include <sstream>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>


HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

static std::string inputMasked() {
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

void ATMSystem::handleUserSession(const std::string& id) {
    while (true) {
        SetConsoleTextAttribute(hConsole, 14);
        std::cout << "\n********** MENU USER **********\n";
        std::cout << "1. Xem thong tin tai khoan\n";
        std::cout << "2. Rut tien\n";
        std::cout << "3. Chuyen tien\n";
        std::cout << "4. Xem noi dung giao dich\n";
        std::cout << "5. Doi ma PIN\n";
        std::cout << "6. Thoat\n";
        std::cout << "******************************\n";
        SetConsoleTextAttribute(hConsole, 7);
        std::cout << "Nhap lua chon: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Lua chon khong hop le!\n";
            continue;
        }

        if (choice == 1) {
            TaiKhoan tk = m_taiKhoanManager.docTaiKhoan(id);
            if (tk.getId().empty()) {
                std::cout << "Khong the doc thong tin tai khoan!\n";
            }
            else {
                std::cout << "\n********** THONG TIN TAI KHOAN **********\n";
                std::cout << "ID: " << tk.getId() << "\n";
                std::cout << "Ten: " << tk.getTen() << "\n";
                std::cout << "So du: " << tk.getSoDu() << " " << tk.getDonVi() << "\n";
            }
        }

        else if (choice == 2) {
            TaiKhoan tk = m_taiKhoanManager.docTaiKhoan(id);
            if (tk.getId().empty()) {
                std::cout << "Khong the doc thong tin tai khoan!\n";
            }
            else {
                long long soTien;
                while (true) {
                    std::cout << "Nhap so tien can rut: ";
                    if (!(std::cin >> soTien)) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "Gia tri nhap khong hop le!\n";
                        continue;
                    }
                    if (soTien < 50000) {
                        std::cout << "So tien phai >= 50000!\n";
                        continue;
                    }
                    if (soTien % 50000 != 0) {
                        std::cout << "So tien phai la boi cua 50000!\n";
                        continue;
                    }
                    if (soTien > tk.getSoDu() - 50000) {
                        std::cout << "So du khong du (phai giu lai toi thieu 50000)!\n";
                        continue;
                    }
                    break;
                }
                tk.rutTien(soTien);
                m_taiKhoanManager.ghiTaiKhoan(tk);
                std::ostringstream nd;
                nd << "Rut tien: -" << soTien << " " << tk.getDonVi();
                m_taiKhoanManager.ghiLichSu(id, nd.str());
                std::cout << "Rut tien thanh cong. So du con lai: " << tk.getSoDu() << " " << tk.getDonVi() << "\n";
            }
        }

        else if (choice == 3) {
            std::string idNhan;
            while (true) {
                std::cout << "Nhap ID nguoi nhan (14 chu so): ";
                std::cin >> idNhan;
                if (!m_theTuManager.kiemTraIDHopLe(idNhan)) {
                    std::cout << "ID khong hop le!\n";
                    continue;
                }
                if (idNhan == id) {
                    std::cout << "Khong the chuyen cho chinh minh!\n";
                    continue;
                }
                if (!m_theTuManager.tonTaiID(idNhan)) {
                    std::cout << "Tai khoan nhan khong ton tai!\n";
                    continue;
                }
                break;
            }

            TaiKhoan taiKhoanGui = m_taiKhoanManager.docTaiKhoan(id);
            TaiKhoan taiKhoanNhan = m_taiKhoanManager.docTaiKhoan(idNhan);
            if (taiKhoanGui.getId().empty() || taiKhoanNhan.getId().empty()) {
                std::cout << "Loi doc thong tin tai khoan!\n";
            }
            else {
                long long soTien;
                while (true) {
                    std::cout << "Nhap so tien can chuyen: ";
                    if (!(std::cin >> soTien)) {
                        std::cin.clear();
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        std::cout << "Gia tri nhap khong hop le!\n";
                        continue;
                    }
                    if (soTien < 50000) {
                        std::cout << "So tien phai >= 50000!\n";
                        continue;
                    }
                    if (soTien % 50000 != 0) {
                        std::cout << "So tien phai la boi cua 50000!\n";
                        continue;
                    }
                    if (soTien > taiKhoanGui.getSoDu() - 50000) {
                        std::cout << "So du khong du (phai giu lai toi thieu 50000)!\n";
                        continue;
                    }
                    break;
                }

                taiKhoanGui.rutTien(soTien);
                taiKhoanNhan.napTien(soTien);
                m_taiKhoanManager.ghiTaiKhoan(taiKhoanGui);
                m_taiKhoanManager.ghiTaiKhoan(taiKhoanNhan);

                std::ostringstream ndGui;
                ndGui << "Chuyen tien: -" << soTien << " " << taiKhoanGui.getDonVi()
                    << " -> " << idNhan << " (" << taiKhoanNhan.getTen() << ")"
                    << " | So du con lai: " << taiKhoanGui.getSoDu() << " " << taiKhoanGui.getDonVi();
                m_taiKhoanManager.ghiLichSu(id, ndGui.str());

                std::ostringstream ndNhan;
                ndNhan << "Nhan tien: +" << soTien << " " << taiKhoanNhan.getDonVi()
                    << " <- " << id << " (" << taiKhoanGui.getTen() << ")"
                    << " | So du moi: " << taiKhoanNhan.getSoDu() << " " << taiKhoanNhan.getDonVi();
                m_taiKhoanManager.ghiLichSu(idNhan, ndNhan.str());

                std::cout << "Chuyen tien thanh cong. So du con lai: " << taiKhoanGui.getSoDu() << " " << taiKhoanGui.getDonVi() << "\n";
            }
        }

        else if (choice == 4) {
            std::string path = "data/LSDG/" + id + ".txt";
            std::ifstream f(path);
            if (!f.is_open()) {
                std::cout << "Khong the mo file lich su!\n";
            }
            else {
                std::string line;
                bool has = false;
                std::cout << "\n********** LICH SU GIAO DICH **********\n";
                while (std::getline(f, line)) {
                    has = true;
                    std::cout << line << "\n";
                }
                if (!has) std::cout << "Chua co giao dich nao!\n";
                f.close();
            }
        }

        else if (choice == 5) {
            TheTu* card = m_theTuManager.timTheTu(id);
            if (!card) {
                std::cout << "Khong tim thay the!\n";
            }
            else {
                std::string pinCu;
                std::cout << "Nhap ma PIN cu: ";
                std::cin >> pinCu;
                if (pinCu != card->getPin()) {
                    std::cout << "Ma PIN cu khong dung!\n";
                }
                else {
                    std::string pinMoi, xacNhan;
                    while (true) {
                        std::cout << "Nhap ma PIN moi (6 chu so): ";
                        std::cin >> pinMoi;
                        if (pinMoi.size() != 6 || pinMoi.find_first_not_of("0123456789") != std::string::npos) {
                            std::cout << "Ma PIN khong hop le!\n";
                            continue;
                        }
                        if (pinMoi == "123456") {
                            std::cout << "Ma PIN moi khong duoc trung ma PIN mac dinh!\n";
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
                    m_theTuManager.ghiFile("data/TheTu.txt");
                    std::cout << "Doi ma PIN thanh cong!\n";
                }
            }
        }

        else if (choice == 6) {
            std::cout << "Thoat user...\n";
            break;
        }

        else {
            std::cout << "Lua chon khong hop le!\n";
        }
    }
}

std::string ATMSystem::dangNhapUser() {
    std::string id;
    std::cout << "\n********** DANG NHAP USER **********\n";
    std::cout << "Nhap ID (14 chu so): ";
    std::cin >> id;
    if (!m_theTuManager.kiemTraIDHopLe(id)) {
        std::cout << "ID khong hop le\n";
        return "";
    }
    TheTu* card = m_theTuManager.timTheTu(id);
    if (!card) {
        std::cout << "ID khong ton tai\n";
        return "";
    }
    if (card->isLocked()) {
        std::cout << "Tai khoan da bi khoa, lien he QTV de mo khoa\n";
        return "";
    }
    int attempts = 0;
    while (attempts < 3) {
        std::cout << "Nhap ma PIN: ";
        std::string pin = inputMasked();
        if (pin == card->getPin()) {
            std::cout << "Dang nhap thanh cong\n";
            if (card->getPin() == "123456") {
                std::cout << "Day la lan dang nhap dau tien. Yeu cau doi ma PIN.\n";
                std::string pinMoi, xacNhan;
                while (true) {
                    std::cout << "Nhap ma PIN moi (6 chu so): ";
                    std::cin >> pinMoi;
                    if (pinMoi.size() != 6 || pinMoi.find_first_not_of("0123456789") != std::string::npos) {
                        std::cout << "Ma PIN khong hop le!\n";
                        continue;
                    }
                    if (pinMoi == "123456") {
                        std::cout << "Ma PIN moi khong duoc trung ma PIN mac dinh!\n";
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
                m_theTuManager.ghiFile("data/TheTu.txt");
                std::cout << "Doi ma PIN thanh cong. Tiep tuc dang nhap...\n";
            }
            return id;
        }
        else {
            attempts++;
            std::cout << "Sai ma PIN, con lai " << (3 - attempts) << " lan\n";
        }
    }
    card->setLocked(true);
    m_theTuManager.ghiFile("data/TheTu.txt");
    std::cout << "Ban da nhap sai 3 lan, tai khoan bi khoa\n";
    return "";
}

void ATMSystem::run() {
    m_adminManager.docFileAdmin("data/Admin.txt");
    m_theTuManager.docFile("data/TheTu.txt");

    int chon = 0;
    do {
        SetConsoleTextAttribute(hConsole, 14);
        std::cout << "\n********** HE THONG ATM **********\n";
        std::cout << "1. Dang nhap Admin\n";
        std::cout << "2. Dang nhap User\n";
        std::cout << "3. Thoat\n";
        std::cout << "**********************************\n";
        SetConsoleTextAttribute(hConsole, 7);
        std::cout << "Nhap lua chon: ";
        std::cin >> chon;

        switch (chon) {
        case 1:
            if (m_adminManager.dangNhap()) {
                int luaChon = 0;
                do {
                    SetConsoleTextAttribute(hConsole, 14);
                    std::cout << "\n********** MENU ADMIN **********\n";
                    std::cout << "1. Xem danh sach the tu\n";
                    std::cout << "2. Them tai khoan moi\n";
                    std::cout << "3. Xoa tai khoan\n";
                    std::cout << "4. Mo khoa tai khoan\n";
                    std::cout << "5. Doi ma PIN\n";
                    std::cout << "6. Dang xuat\n";
                    std::cout << "********************************\n";
                    SetConsoleTextAttribute(hConsole, 7);
                    std::cout << "Nhap lua chon: ";
                    std::cin >> luaChon;

                    switch (luaChon) {
                    case 1:
                        m_theTuManager.xemDanhSach();
                        break;
                    case 2:
                        m_theTuManager.themTaiKhoanMoi();
                        break;
                    case 3:
                        m_theTuManager.xoaTaiKhoan();
                        break;
                    case 4:
                        m_theTuManager.moKhoaTaiKhoan();
                        break;
                    case 5:
                        m_theTuManager.doiMaPin();
                        break;
                    case 6:
                        std::cout << "Dang xuat khoi che do admin...\n";
                        break;
                    default:
                        std::cout << "Lua chon khong hop le!\n";
                        break;
                    }
                } while (luaChon != 6);
            }
            break;

        case 2: {
            std::string id = dangNhapUser();
            if (!id.empty()) {
                handleUserSession(id);
            }
            break;
        }

        case 3:
            std::cout << "Cam on ban da su dung he thong!\n";
            break;

        default:
            std::cout << "Lua chon khong hop le!\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
    } while (chon != 3);
}
