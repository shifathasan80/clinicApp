#include "clinic/models.hpp"

#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace clinic {

namespace {

int toInt(const std::string& text) {
    try {
        return std::stoi(text);
    } catch (const std::exception&) {
        throw std::runtime_error("Corrupt record: bad integer '" + text + "'");
    }
}

double toDouble(const std::string& text) {
    try {
        return std::stod(text);
    } catch (const std::exception&) {
        throw std::runtime_error("Corrupt record: bad number '" + text + "'");
    }
}

void requireFields(const std::vector<std::string>& parts, std::size_t expected,
                   const char* what) {
    if (parts.size() != expected) {
        throw std::runtime_error(std::string("Corrupt ") + what + " record");
    }
}

}  // namespace

std::vector<std::string> splitCsv(const std::string& line) {
    std::vector<std::string> out;
    std::string current;
    std::stringstream stream(line);
    while (std::getline(stream, current, ',')) {
        out.push_back(current);
    }
    if (!line.empty() && line.back() == ',') {
        out.emplace_back();
    }
    return out;
}

std::string sanitize(const std::string& text) {
    std::string out = text;
    for (char& c : out) {
        if (c == ',' || c == '\n' || c == '\r') {
            c = ' ';
        }
    }
    return out;
}

std::string formatMoney(double value) {
    std::ostringstream out;
    out << std::fixed << std::setprecision(2) << value;
    return out.str();
}

// ---- Patient ----
std::string Patient::toCsv() const {
    return std::to_string(id) + "," + sanitize(name) + "," + std::to_string(age) + "," +
           sanitize(phone);
}

Patient Patient::fromCsv(const std::string& line) {
    const auto parts = splitCsv(line);
    requireFields(parts, 4, "patient");
    Patient p;
    p.id = toInt(parts[0]);
    p.name = parts[1];
    p.age = toInt(parts[2]);
    p.phone = parts[3];
    return p;
}

// ---- Doctor ----
std::string Doctor::toCsv() const {
    return std::to_string(id) + "," + sanitize(name) + "," + sanitize(specialty) + "," +
           formatMoney(fee);
}

Doctor Doctor::fromCsv(const std::string& line) {
    const auto parts = splitCsv(line);
    requireFields(parts, 4, "doctor");
    Doctor d;
    d.id = toInt(parts[0]);
    d.name = parts[1];
    d.specialty = parts[2];
    d.fee = toDouble(parts[3]);
    return d;
}

// ---- Appointment ----
std::string toString(AppointmentStatus status) {
    switch (status) {
        case AppointmentStatus::Scheduled: return "Scheduled";
        case AppointmentStatus::Cancelled: return "Cancelled";
        case AppointmentStatus::Completed: return "Completed";
    }
    return "Unknown";
}

AppointmentStatus statusFromString(const std::string& text) {
    if (text == "Scheduled") {
        return AppointmentStatus::Scheduled;
    }
    if (text == "Cancelled") {
        return AppointmentStatus::Cancelled;
    }
    if (text == "Completed") {
        return AppointmentStatus::Completed;
    }
    throw std::runtime_error("Corrupt record: unknown status '" + text + "'");
}

std::string Appointment::toCsv() const {
    return std::to_string(id) + "," + std::to_string(patientId) + "," +
           std::to_string(doctorId) + "," + date + "," + time + "," + toString(status);
}

Appointment Appointment::fromCsv(const std::string& line) {
    const auto parts = splitCsv(line);
    requireFields(parts, 6, "appointment");
    Appointment a;
    a.id = toInt(parts[0]);
    a.patientId = toInt(parts[1]);
    a.doctorId = toInt(parts[2]);
    a.date = parts[3];
    a.time = parts[4];
    a.status = statusFromString(parts[5]);
    return a;
}

// ---- Bill ----
std::string Bill::toCsv() const {
    return std::to_string(id) + "," + std::to_string(appointmentId) + "," +
           formatMoney(amount) + "," + formatMoney(discount) + "," + formatMoney(total) + "," +
           (paid ? "1" : "0");
}

Bill Bill::fromCsv(const std::string& line) {
    const auto parts = splitCsv(line);
    requireFields(parts, 6, "bill");
    Bill b;
    b.id = toInt(parts[0]);
    b.appointmentId = toInt(parts[1]);
    b.amount = toDouble(parts[2]);
    b.discount = toDouble(parts[3]);
    b.total = toDouble(parts[4]);
    b.paid = parts[5] == "1";
    return b;
}

}  // namespace clinic
