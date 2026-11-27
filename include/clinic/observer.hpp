#pragma once
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>

#include "clinic/models.hpp"

namespace clinic {

enum class EventType : std::uint8_t { Booked, Cancelled, Completed };

struct AppointmentEvent {
    EventType type;
    Appointment appointment;
};

std::string describe(const AppointmentEvent& event);

// OBSERVER (behavioral pattern): AppointmentService notifies every subscriber.
class IAppointmentObserver {
public:
    virtual ~IAppointmentObserver() = default;
    virtual void onEvent(const AppointmentEvent& event) = 0;
};

class ConsoleNotifier : public IAppointmentObserver {
public:
    explicit ConsoleNotifier(std::ostream& out = std::cout) : out_(out) {}
    void onEvent(const AppointmentEvent& event) override;

private:
    std::ostream& out_;
};

class FileLogNotifier : public IAppointmentObserver {
public:
    explicit FileLogNotifier(std::string path) : path_(std::move(path)) {}
    void onEvent(const AppointmentEvent& event) override;

private:
    std::string path_;
};

}  // namespace clinic
