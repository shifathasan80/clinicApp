#include "clinic/facade.hpp"

#include <filesystem>

namespace clinic {

std::string ClinicFacade::prepare(const std::string& dir) {
    std::filesystem::create_directories(dir);
    return dir;
}

ClinicFacade::ClinicFacade(const std::string& dataDir, const std::string& gatewayType)
    : dataDir_(prepare(dataDir)),
      patientRepo_(dataDir_ + "/patients.csv"),
      doctorRepo_(dataDir_ + "/doctors.csv"),
      appointmentRepo_(dataDir_ + "/appointments.csv"),
      billRepo_(dataDir_ + "/bills.csv"),
      gateway_(PaymentGatewayFactory::create(gatewayType)),
      console_(),
      eventLog_(dataDir_ + "/events.log"),
      patientService_(patientRepo_),
      doctorService_(doctorRepo_),
      appointmentService_(appointmentRepo_, patientRepo_, doctorRepo_),
      billingService_(billRepo_, appointmentRepo_, doctorRepo_, patientRepo_, *gateway_),
      reportService_(appointmentRepo_, billRepo_) {
    appointmentService_.subscribe(&console_);
    appointmentService_.subscribe(&eventLog_);
}

Patient ClinicFacade::addPatient(const std::string& name, int age, const std::string& phone) {
    return patientService_.add(name, age, phone);
}

Doctor ClinicFacade::addDoctor(const std::string& name, const std::string& specialty,
                               double fee) {
    return doctorService_.add(name, specialty, fee);
}

Appointment ClinicFacade::book(int patientId, int doctorId, const std::string& date,
                               const std::string& time) {
    return appointmentService_.book(patientId, doctorId, date, time);
}

void ClinicFacade::cancel(int appointmentId) { appointmentService_.cancel(appointmentId); }

void ClinicFacade::complete(int appointmentId) { appointmentService_.complete(appointmentId); }

Bill ClinicFacade::generateBill(int appointmentId) {
    return billingService_.generate(appointmentId);
}

bool ClinicFacade::payBill(int billId) { return billingService_.pay(billId); }

std::vector<Patient> ClinicFacade::patients() const { return patientService_.list(); }

std::vector<Doctor> ClinicFacade::doctors() const { return doctorService_.list(); }

std::vector<Appointment> ClinicFacade::schedule(const std::string& date) const {
    return reportService_.dailySchedule(date);
}

double ClinicFacade::revenue() const { return reportService_.totalRevenue(); }

std::map<int, int> ClinicFacade::workload() const {
    return reportService_.appointmentsPerDoctor();
}

std::string ClinicFacade::gatewayName() const { return gateway_->name(); }

}  // namespace clinic
