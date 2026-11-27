#include "clinic/services.hpp"

#include <algorithm>
#include <stdexcept>

#include "clinic/validation.hpp"

namespace clinic {

// ---------------- PatientService ----------------
Patient PatientService::add(const std::string& name, int age, const std::string& phone) {
    if (isBlank(name)) {
        throw std::invalid_argument("Patient name must not be empty");
    }
    if (age < 0 || age > 120) {
        throw std::invalid_argument("Patient age must be between 0 and 120");
    }
    if (isBlank(phone)) {
        throw std::invalid_argument("Patient phone must not be empty");
    }
    Patient p;
    p.id = repo_.nextId();
    p.name = name;
    p.age = age;
    p.phone = phone;
    repo_.save(p);
    return p;
}

// ---------------- DoctorService ----------------
Doctor DoctorService::add(const std::string& name, const std::string& specialty, double fee) {
    if (isBlank(name)) {
        throw std::invalid_argument("Doctor name must not be empty");
    }
    if (isBlank(specialty)) {
        throw std::invalid_argument("Doctor specialty must not be empty");
    }
    if (fee <= 0.0) {
        throw std::invalid_argument("Doctor fee must be greater than zero");
    }
    Doctor d;
    d.id = repo_.nextId();
    d.name = name;
    d.specialty = specialty;
    d.fee = fee;
    repo_.save(d);
    return d;
}

// ---------------- AppointmentService ----------------
void AppointmentService::subscribe(IAppointmentObserver* observer) {
    if (observer != nullptr) {
        observers_.push_back(observer);
    }
}

void AppointmentService::notify(const AppointmentEvent& event) {
    for (IAppointmentObserver* observer : observers_) {
        observer->onEvent(event);
    }
}

Appointment AppointmentService::book(int patientId, int doctorId, const std::string& date,
                                     const std::string& time) {
    if (!isValidDate(date)) {
        throw std::invalid_argument("Invalid date, use YYYY-MM-DD");
    }
    if (!isValidTime(time)) {
        throw std::invalid_argument("Invalid time, use HH:MM");
    }
    if (!patients_.find(patientId)) {
        throw std::runtime_error("Patient not found");
    }
    if (!doctors_.find(doctorId)) {
        throw std::runtime_error("Doctor not found");
    }
    for (const Appointment& existing : appointments_.all()) {
        if (existing.doctorId == doctorId && existing.date == date && existing.time == time &&
            existing.status == AppointmentStatus::Scheduled) {
            throw std::runtime_error("Slot already booked");
        }
    }
    Appointment appt;
    appt.id = appointments_.nextId();
    appt.patientId = patientId;
    appt.doctorId = doctorId;
    appt.date = date;
    appt.time = time;
    appt.status = AppointmentStatus::Scheduled;
    appointments_.save(appt);
    notify({EventType::Booked, appt});
    return appt;
}

Appointment& AppointmentService::transition(Appointment& appt, AppointmentStatus to,
                                            EventType event) {
    if (appt.status != AppointmentStatus::Scheduled) {
        throw std::runtime_error("Only scheduled appointments can be changed");
    }
    appt.status = to;
    appointments_.save(appt);
    notify({event, appt});
    return appt;
}

void AppointmentService::cancel(int appointmentId) {
    auto appt = appointments_.find(appointmentId);
    if (!appt) {
        throw std::runtime_error("Appointment not found");
    }
    transition(*appt, AppointmentStatus::Cancelled, EventType::Cancelled);
}

void AppointmentService::complete(int appointmentId) {
    auto appt = appointments_.find(appointmentId);
    if (!appt) {
        throw std::runtime_error("Appointment not found");
    }
    transition(*appt, AppointmentStatus::Completed, EventType::Completed);
}

// ---------------- BillingService ----------------
Bill BillingService::generate(int appointmentId) {
    const auto appt = appointments_.find(appointmentId);
    if (!appt) {
        throw std::runtime_error("Appointment not found");
    }
    if (appt->status != AppointmentStatus::Completed) {
        throw std::runtime_error("Only completed appointments can be billed");
    }
    for (const Bill& existing : bills_.all()) {
        if (existing.appointmentId == appointmentId) {
            throw std::runtime_error("Bill already exists for this appointment");
        }
    }
    const auto doctor = doctors_.find(appt->doctorId);
    const auto patient = patients_.find(appt->patientId);
    if (!doctor || !patient) {
        throw std::runtime_error("Appointment refers to a missing patient or doctor");
    }

    const auto strategy = DiscountStrategyFactory::forAge(patient->age);
    Bill bill;
    bill.id = bills_.nextId();
    bill.appointmentId = appointmentId;
    bill.amount = doctor->fee;
    bill.discount = strategy->discountFor(bill.amount);
    bill.total = bill.amount - bill.discount;
    bill.paid = false;
    bills_.save(bill);
    return bill;
}

bool BillingService::pay(int billId) {
    auto bill = bills_.find(billId);
    if (!bill) {
        throw std::runtime_error("Bill not found");
    }
    if (bill->paid) {
        throw std::runtime_error("Bill already paid");
    }
    if (!gateway_.charge(bill->id, bill->total)) {
        return false;
    }
    bill->paid = true;
    bills_.save(*bill);
    return true;
}

// ---------------- ReportService ----------------
std::vector<Appointment> ReportService::dailySchedule(const std::string& date) const {
    std::vector<Appointment> result;
    for (const Appointment& a : appointments_.all()) {
        if (a.date == date && a.status != AppointmentStatus::Cancelled) {
            result.push_back(a);
        }
    }
    std::sort(result.begin(), result.end(),
              [](const Appointment& x, const Appointment& y) { return x.time < y.time; });
    return result;
}

double ReportService::totalRevenue() const {
    double sum = 0.0;
    for (const Bill& b : bills_.all()) {
        if (b.paid) {
            sum += b.total;
        }
    }
    return sum;
}

std::map<int, int> ReportService::appointmentsPerDoctor() const {
    std::map<int, int> counts;
    for (const Appointment& a : appointments_.all()) {
        if (a.status != AppointmentStatus::Cancelled) {
            ++counts[a.doctorId];
        }
    }
    return counts;
}

}  // namespace clinic
