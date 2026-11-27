#pragma once
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "clinic/services.hpp"

namespace clinic {

// FACADE (structural pattern): one simple entry point for the UI. It wires the
// repositories, services, gateway and observers together so the UI knows nothing
// about them.
class ClinicFacade {
public:
    ClinicFacade(const std::string& dataDir, const std::string& gatewayType);
    ClinicFacade(const ClinicFacade&) = delete;
    ClinicFacade& operator=(const ClinicFacade&) = delete;

    Patient addPatient(const std::string& name, int age, const std::string& phone);
    Doctor addDoctor(const std::string& name, const std::string& specialty, double fee);
    Appointment book(int patientId, int doctorId, const std::string& date,
                     const std::string& time);
    void cancel(int appointmentId);
    void complete(int appointmentId);
    Bill generateBill(int appointmentId);
    bool payBill(int billId);

    std::vector<Patient> patients() const;
    std::vector<Doctor> doctors() const;
    std::vector<Appointment> schedule(const std::string& date) const;
    double revenue() const;
    std::map<int, int> workload() const;
    std::string gatewayName() const;

private:
    static std::string prepare(const std::string& dir);

    std::string dataDir_;
    FileRepository<Patient> patientRepo_;
    FileRepository<Doctor> doctorRepo_;
    FileRepository<Appointment> appointmentRepo_;
    FileRepository<Bill> billRepo_;
    std::unique_ptr<IPaymentGateway> gateway_;
    ConsoleNotifier console_;
    FileLogNotifier eventLog_;
    PatientService patientService_;
    DoctorService doctorService_;
    AppointmentService appointmentService_;
    BillingService billingService_;
    ReportService reportService_;
};

}  // namespace clinic
