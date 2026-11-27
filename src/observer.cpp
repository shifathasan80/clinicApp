#include "clinic/observer.hpp"

#include <fstream>

namespace clinic {

std::string describe(const AppointmentEvent& event) {
    const char* label = "UPDATED";
    switch (event.type) {
        case EventType::Booked: label = "BOOKED"; break;
        case EventType::Cancelled: label = "CANCELLED"; break;
        case EventType::Completed: label = "COMPLETED"; break;
    }
    const Appointment& a = event.appointment;
    return "Appointment #" + std::to_string(a.id) + " " + label + ": patient " +
           std::to_string(a.patientId) + " with doctor " + std::to_string(a.doctorId) + " on " +
           a.date + " at " + a.time;
}

void ConsoleNotifier::onEvent(const AppointmentEvent& event) {
    out_ << "[NOTIFY] " << describe(event) << '\n';
}

void FileLogNotifier::onEvent(const AppointmentEvent& event) {
    std::ofstream out(path_, std::ios::app);
    if (out) {
        out << describe(event) << '\n';
    }
}

}  // namespace clinic
