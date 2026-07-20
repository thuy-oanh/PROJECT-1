#include "../include/Admin.h"

Admin::Admin(const std::string& user, const std::string& pass)
    : m_strUser(user), m_strPassword(pass) {
}

std::string Admin::getUser() const {
    return m_strUser; 
}

std::string Admin::getPassword() const { 
    return m_strPassword; 
}
