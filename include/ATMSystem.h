#pragma once
#include <string>
#include "AdminManager.h"
#include "TheTuManager.h"
#include "TaiKhoanManager.h"

class ATMSystem {
private:
    AdminManager m_adminManager;
    TheTuManager m_theTuManager;
    TaiKhoanManager m_taiKhoanManager;

    std::string dangNhapUser();
    void handleUserSession(const std::string& id);

public:
    void run();
};
