#pragma once
#include <string>

class TheTu {
private:
    std::string m_strId;
    std::string m_strPin;
    bool m_bLocked;

public:
    TheTu();
    TheTu(const std::string& id, const std::string& pin, bool locked);
    std::string getId() const;
    std::string getPin() const;
    bool isLocked() const;
    void setPin(const std::string& newPin);
    void setLocked(bool state);
};
