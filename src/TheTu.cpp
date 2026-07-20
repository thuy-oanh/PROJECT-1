#include "../include/TheTu.h"

TheTu::TheTu() : m_strId(""), m_strPin(""), m_bLocked(false) {}

TheTu::TheTu(const std::string& id, const std::string& pin, bool locked)
    : m_strId(id), m_strPin(pin), m_bLocked(locked) {
}

std::string TheTu::getId() const { 
    return m_strId; 
}

std::string TheTu::getPin() const { 
    return m_strPin; 
}

bool TheTu::isLocked() const { 
    return m_bLocked; 
}

void TheTu::setPin(const std::string& newPin) { 
    m_strPin = newPin; 
}

void TheTu::setLocked(bool state) { 
    m_bLocked = state; 
}
