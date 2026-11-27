#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <sstream>

#include "clinic/facade.hpp"
#include "clinic/services.hpp"

using namespace clinic;

TEST(ReportServiceTest, DailyScheduleIsSortedAndSkipsCancelled) {
    InMemoryRepository<Appointment> appointments;
    InMemoryRepository<Bill> bills;
    appointments.save({1, 1, 1, "2026-12-01", "11:00", AppointmentStatus::Scheduled});
    appointments.save({2, 1, 1, "2026-12-01", "09:00", AppointmentStatus::Scheduled});
    appointments.save({3, 1, 1, "2026-12-01", "10:00", AppointmentStatus::Cancelled});
    appointments.save({4, 1, 1, "2026-12-02", "08:00", AppointmentStatus::Scheduled});
    ReportService report(appointments, bills);

    const auto schedule = report.dailySchedule("2026-12-01");
    ASSERT_EQ(schedule.size(), 2u);
    EXPECT_EQ(schedule[0].time, "09:00");
    EXPECT_EQ(schedule[1].time, "11:00");
    EXPECT_TRUE(report.dailySchedule("2027-01-01").empty());
}

TEST(ReportServiceTest, RevenueCountsOnlyPaidBills) {
    InMemoryRepository<Appointment> appointments;
    InMemoryRepository<Bill> bills;
    bills.save({1, 1, 500, 0, 500, true});
    bills.save({2, 2, 500, 100, 400, true});
    bills.save({3, 3, 900, 0, 900, false});
    ReportService report(appointments, bills);
    EXPECT_NEAR(report.totalRevenue(), 900.0, 1e-9);
}

TEST(ReportServiceTest, WorkloadCountsPerDoctor) {
    InMemoryRepository<Appointment> appointments;
    InMemoryRepository<Bill> bills;
    appointments.save({1, 1, 1, "2026-12-01", "09:00", AppointmentStatus::Scheduled});
    appointments.save({2, 1, 1, "2026-12-01", "10:00", AppointmentStatus::Completed});
    appointments.save({3, 1, 2, "2026-12-01", "10:00", AppointmentStatus::Scheduled});
    appointments.save({4, 1, 2, "2026-12-01", "11:00", AppointmentStatus::Cancelled});
    ReportService report(appointments, bills);
    const auto load = report.appointmentsPerDoctor();
    EXPECT_EQ(load.at(1), 2);
    EXPECT_EQ(load.at(2), 1);
}

class FacadeFixture : public ::testing::Test {
protected:
    void SetUp() override {
        const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
        dir = (std::filesystem::temp_directory_path() / ("clinic_facade_" + std::to_string(stamp)))
                  .string();
        quiet = std::cout.rdbuf(sink.rdbuf());  // silence console notifier
    }
    void TearDown() override {
        std::cout.rdbuf(quiet);
        std::filesystem::remove_all(dir);
    }
    std::string dir;
    std::ostringstream sink;
    std::streambuf* quiet = nullptr;
};

TEST_F(FacadeFixture, FullWorkflowAndPersistence) {
    {
        ClinicFacade clinic(dir, "cash");
        const Patient p = clinic.addPatient("Alice", 65, "111");
        const Doctor d = clinic.addDoctor("Dr. Karim", "Cardiology", 800);
        const Appointment a = clinic.book(p.id, d.id, "2026-12-01", "10:00");
        clinic.complete(a.id);
        const Bill b = clinic.generateBill(a.id);
        EXPECT_NEAR(b.total, 640.0, 1e-9);
        EXPECT_TRUE(clinic.payBill(b.id));
        EXPECT_NEAR(clinic.revenue(), 640.0, 1e-9);
        EXPECT_EQ(clinic.gatewayName(), "cash");
    }
    // A new instance must see everything saved by the first one.
    ClinicFacade reopened(dir, "cash");
    EXPECT_EQ(reopened.patients().size(), 1u);
    EXPECT_EQ(reopened.doctors().size(), 1u);
    EXPECT_EQ(reopened.schedule("2026-12-01").size(), 1u);
    EXPECT_NEAR(reopened.revenue(), 640.0, 1e-9);
    EXPECT_EQ(reopened.workload().at(1), 1);
}

TEST_F(FacadeFixture, CancelFlowWritesEventLog) {
    ClinicFacade clinic(dir, "card");
    const Patient p = clinic.addPatient("Bob", 30, "222");
    const Doctor d = clinic.addDoctor("Dr. Sara", "Dermatology", 500);
    const Appointment a = clinic.book(p.id, d.id, "2026-12-05", "09:00");
    clinic.cancel(a.id);
    EXPECT_TRUE(clinic.schedule("2026-12-05").empty());

    std::ifstream log(dir + "/events.log");
    std::stringstream content;
    content << log.rdbuf();
    EXPECT_NE(content.str().find("BOOKED"), std::string::npos);
    EXPECT_NE(content.str().find("CANCELLED"), std::string::npos);
}

TEST_F(FacadeFixture, UnknownGatewayFailsFast) {
    EXPECT_THROW(ClinicFacade(dir, "bitcoin"), std::invalid_argument);
}
