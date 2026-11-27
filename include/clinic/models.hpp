#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace clinic {

// Helpers shared by all models (CSV persistence format).
std::vector<std::string> splitCsv(const std::string& line);
std::string sanitize(const std::string& text);  // removes commas/newlines
std::string formatMoney(double value);          // 2 decimal places

struct Patient {
    int id = 0;
    std::string name;
    int age = 0;
    std::string phone;

    std::string toCsv() const;
    static Patient fromCsv(const std::string& line);
};

struct Doctor {
    int id = 0;
    std::string name;
    std::string specialty;
    double fee = 0.0;

    std::string toCsv() const;
    static Doctor fromCsv(const std::string& line);
};

enum class AppointmentStatus : std::uint8_t { Scheduled, Cancelled, Completed };

std::string toString(AppointmentStatus status);
AppointmentStatus statusFromString(const std::string& text);

struct Appointment {
    int id = 0;
    int patientId = 0;
    int doctorId = 0;
    std::string date;  // YYYY-MM-DD
    std::string time;  // HH:MM
    AppointmentStatus status = AppointmentStatus::Scheduled;

    std::string toCsv() const;
    static Appointment fromCsv(const std::string& line);
};

struct Bill {
    int id = 0;
    int appointmentId = 0;
    double amount = 0.0;
    double discount = 0.0;
    double total = 0.0;
    bool paid = false;

    std::string toCsv() const;
    static Bill fromCsv(const std::string& line);
};

}  // namespace clinic
