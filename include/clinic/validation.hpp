#pragma once
#include <cctype>
#include <string>

namespace clinic {

inline bool allDigits(const std::string& s, std::size_t from, std::size_t count) {
    for (std::size_t i = from; i < from + count; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
            return false;
        }
    }
    return true;
}

// Expects YYYY-MM-DD.
inline bool isValidDate(const std::string& d) {
    if (d.size() != 10 || d[4] != '-' || d[7] != '-') {
        return false;
    }
    if (!allDigits(d, 0, 4) || !allDigits(d, 5, 2) || !allDigits(d, 8, 2)) {
        return false;
    }
    const int month = std::stoi(d.substr(5, 2));
    const int day = std::stoi(d.substr(8, 2));
    return month >= 1 && month <= 12 && day >= 1 && day <= 31;
}

// Expects HH:MM (24 hour).
inline bool isValidTime(const std::string& t) {
    if (t.size() != 5 || t[2] != ':') {
        return false;
    }
    if (!allDigits(t, 0, 2) || !allDigits(t, 3, 2)) {
        return false;
    }
    const int hour = std::stoi(t.substr(0, 2));
    const int minute = std::stoi(t.substr(3, 2));
    return hour <= 23 && minute <= 59;
}

inline bool isBlank(const std::string& s) {
    for (char c : s) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

}  // namespace clinic
