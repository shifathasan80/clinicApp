// Clinic Appointment & Billing System - console interface.
// Usage: clinic_app [data_dir] [cash|card]
#include <iostream>
#include <stdexcept>
#include <string>

#include "clinic/facade.hpp"

namespace {

std::string prompt(const std::string& label) {
    std::cout << label << ": ";
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int promptInt(const std::string& label) {
    const std::string text = prompt(label);
    try {
        return std::stoi(text);
    } catch (const std::exception&) {
        throw std::invalid_argument("Expected a whole number");
    }
}

double promptDouble(const std::string& label) {
    const std::string text = prompt(label);
    try {
        return std::stod(text);
    } catch (const std::exception&) {
        throw std::invalid_argument("Expected a number");
    }
}

void printMenu() {
    std::cout << "\n===== Clinic Appointment & Billing System =====\n"
              << " 1) Add patient          2) Add doctor\n"
              << " 3) Book appointment     4) Cancel appointment\n"
              << " 5) Complete appointment 6) Generate bill\n"
              << " 7) Pay bill             8) Daily schedule\n"
              << " 9) Revenue report      10) List patients\n"
              << "11) List doctors         0) Exit\n"
              << "Choice: ";
}

void handle(clinic::ClinicFacade& app, int choice) {
    using namespace clinic;
    switch (choice) {
        case 1: {
            const std::string name = prompt("Name");
            const int age = promptInt("Age");
            const std::string phone = prompt("Phone");
            const Patient p = app.addPatient(name, age, phone);
            std::cout << "Patient added with ID " << p.id << "\n";
            break;
        }
        case 2: {
            const std::string name = prompt("Name");
            const std::string specialty = prompt("Specialty");
            const double fee = promptDouble("Fee");
            const Doctor d = app.addDoctor(name, specialty, fee);
            std::cout << "Doctor added with ID " << d.id << "\n";
            break;
        }
        case 3: {
            const int patientId = promptInt("Patient ID");
            const int doctorId = promptInt("Doctor ID");
            const std::string date = prompt("Date (YYYY-MM-DD)");
            const std::string time = prompt("Time (HH:MM)");
            const Appointment a = app.book(patientId, doctorId, date, time);
            std::cout << "Appointment booked with ID " << a.id << "\n";
            break;
        }
        case 4:
            app.cancel(promptInt("Appointment ID"));
            std::cout << "Appointment cancelled\n";
            break;
        case 5:
            app.complete(promptInt("Appointment ID"));
            std::cout << "Appointment completed\n";
            break;
        case 6: {
            const Bill b = app.generateBill(promptInt("Appointment ID"));
            std::cout << "Bill " << b.id << ": amount " << formatMoney(b.amount) << ", discount "
                      << formatMoney(b.discount) << ", total " << formatMoney(b.total) << "\n";
            break;
        }
        case 7: {
            const bool ok = app.payBill(promptInt("Bill ID"));
            std::cout << (ok ? "Payment successful" : "Payment declined") << " (via "
                      << app.gatewayName() << ")\n";
            break;
        }
        case 8: {
            const auto list = app.schedule(prompt("Date (YYYY-MM-DD)"));
            if (list.empty()) std::cout << "No appointments\n";
            for (const Appointment& a : list) {
                std::cout << a.time << "  #" << a.id << "  patient " << a.patientId << "  doctor "
                          << a.doctorId << "  [" << toString(a.status) << "]\n";
            }
            break;
        }
        case 9: {
            std::cout << "Total revenue (paid bills): " << formatMoney(app.revenue()) << "\n";
            for (const auto& entry : app.workload()) {
                std::cout << "  Doctor " << entry.first << ": " << entry.second
                          << " appointment(s)\n";
            }
            break;
        }
        case 10:
            for (const Patient& p : app.patients()) {
                std::cout << p.id << "  " << p.name << "  age " << p.age << "  " << p.phone
                          << "\n";
            }
            break;
        case 11:
            for (const Doctor& d : app.doctors()) {
                std::cout << d.id << "  " << d.name << "  " << d.specialty << "  fee "
                          << formatMoney(d.fee) << "\n";
            }
            break;
        default:
            std::cout << "Unknown option\n";
    }
}

}  // namespace

int main(int argc, char** argv) {
    const std::string dataDir = argc > 1 ? argv[1] : "data";
    const std::string gateway = argc > 2 ? argv[2] : "cash";
    try {
        clinic::ClinicFacade app(dataDir, gateway);
        std::string line;
        while (true) {
            printMenu();
            if (!std::getline(std::cin, line)) break;
            int choice = -1;
            try {
                choice = std::stoi(line);
            } catch (const std::exception&) {
                std::cout << "Please enter a number from the menu\n";
                continue;
            }
            if (choice == 0) break;
            try {
                handle(app, choice);
            } catch (const std::exception& error) {
                std::cout << "Error: " << error.what() << "\n";
            }
        }
        std::cout << "\nGoodbye!\n";
    } catch (const std::exception& error) {
        std::cerr << "Fatal: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
