#pragma once
#include <string>

class Admin {
private:
    std::string m_strUser;
    std::string m_strPassword;

public:
    Admin(const std::string& user = "", const std::string& pass = "");

    std::string getUser() const;
    std::string getPassword() const;
};

