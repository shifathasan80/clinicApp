#pragma once
#include <map>
#include <optional>
#include <string>
#include <vector>

#include "clinic/discount.hpp"
#include "clinic/models.hpp"
#include "clinic/observer.hpp"
#include "clinic/payment.hpp"
#include "clinic/repository.hpp"

namespace clinic {

// Module 1: Patient management
class PatientService {
public:
    explicit PatientService(IRepository<Patient>& repo) : repo_(repo) {}
    Patient add(const std::string& name, int age, const std::string& phone);
    std::optional<Patient> find(int id) const { return repo_.find(id); }
    std::vector<Patient> list() const { return repo_.all(); }

private:
    IRepository<Patient>& repo_;
};

// Module 2: Doctor management
class DoctorService {
public:
    explicit DoctorService(IRepository<Doctor>& repo) : repo_(repo) {}
    Doctor add(const std::string& name, const std::string& specialty, double fee);
    std::optional<Doctor> find(int id) const { return repo_.find(id); }
    std::vector<Doctor> list() const { return repo_.all(); }

private:
    IRepository<Doctor>& repo_;
};

// Module 3: Appointment scheduling (Subject of the Observer pattern)
class AppointmentService {
public:
    AppointmentService(IRepository<Appointment>& appointments, IRepository<Patient>& patients,
                       IRepository<Doctor>& doctors)
        : appointments_(appointments), patients_(patients), doctors_(doctors) {}

    void subscribe(IAppointmentObserver* observer);  // non-owning

    Appointment book(int patientId, int doctorId, const std::string& date,
                     const std::string& time);
    void cancel(int appointmentId);
    void complete(int appointmentId);
    std::optional<Appointment> find(int id) const { return appointments_.find(id); }
    std::vector<Appointment> list() const { return appointments_.all(); }

private:
    Appointment& transition(Appointment& appt, AppointmentStatus to, EventType event);
    void notify(const AppointmentEvent& event);

    IRepository<Appointment>& appointments_;
    IRepository<Patient>& patients_;
    IRepository<Doctor>& doctors_;
    std::vector<IAppointmentObserver*> observers_;
};

// Module 4: Billing (uses Strategy for discounts and a payment gateway)
class BillingService {
public:
    BillingService(IRepository<Bill>& bills, IRepository<Appointment>& appointments,
                   IRepository<Doctor>& doctors, IRepository<Patient>& patients,
                   IPaymentGateway& gateway)
        : bills_(bills),
          appointments_(appointments),
          doctors_(doctors),
          patients_(patients),
          gateway_(gateway) {}

    Bill generate(int appointmentId);
    bool pay(int billId);  // false if the gateway declines
    std::optional<Bill> find(int id) const { return bills_.find(id); }
    std::vector<Bill> list() const { return bills_.all(); }

private:
    IRepository<Bill>& bills_;
    IRepository<Appointment>& appointments_;
    IRepository<Doctor>& doctors_;
    IRepository<Patient>& patients_;
    IPaymentGateway& gateway_;
};

// Module 5: Reports
class ReportService {
public:
    ReportService(IRepository<Appointment>& appointments, IRepository<Bill>& bills)
        : appointments_(appointments), bills_(bills) {}

    std::vector<Appointment> dailySchedule(const std::string& date) const;
    double totalRevenue() const;
    std::map<int, int> appointmentsPerDoctor() const;

private:
    IRepository<Appointment>& appointments_;
    IRepository<Bill>& bills_;
};

}  // namespace clinic
