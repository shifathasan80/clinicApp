#include <gtest/gtest.h>

#include <stdexcept>

#include "clinic/services.hpp"
#include "mocks.hpp"

using namespace clinic;
using ::testing::_;
using ::testing::DoubleNear;
using ::testing::Return;
using ::testing::StrictMock;

class BillingFixture : public ::testing::Test {
protected:
    // Creates a completed appointment for a patient of the given age and doctor fee.
    int completedAppointment(int age, double fee) {
        const int patientId = patients.nextId();
        patients.save(Patient{patientId, "P", age, "1"});
        const int doctorId = doctors.nextId();
        doctors.save(Doctor{doctorId, "D", "S", fee});
        const int apptId = appointments.nextId();
        appointments.save(
            Appointment{apptId, patientId, doctorId, "2026-12-01", "10:00",
                        AppointmentStatus::Completed});
        return apptId;
    }

    InMemoryRepository<Patient> patients;
    InMemoryRepository<Doctor> doctors;
    InMemoryRepository<Appointment> appointments;
    InMemoryRepository<Bill> bills;
    StrictMock<MockGateway> gateway;
    BillingService svc{bills, appointments, doctors, patients, gateway};
};

TEST_F(BillingFixture, AdultPaysFullFee) {
    const Bill b = svc.generate(completedAppointment(30, 500));
    EXPECT_DOUBLE_EQ(b.amount, 500);
    EXPECT_DOUBLE_EQ(b.discount, 0);
    EXPECT_DOUBLE_EQ(b.total, 500);
    EXPECT_FALSE(b.paid);
}

TEST_F(BillingFixture, SeniorGetsTwentyPercentOff) {
    const Bill b = svc.generate(completedAppointment(60, 500));
    EXPECT_NEAR(b.discount, 100.0, 1e-9);
    EXPECT_NEAR(b.total, 400.0, 1e-9);
}

TEST_F(BillingFixture, ChildGetsTenPercentOff) {
    const Bill b = svc.generate(completedAppointment(11, 500));
    EXPECT_NEAR(b.total, 450.0, 1e-9);
}

TEST_F(BillingFixture, DiscountBoundaryAges) {
    EXPECT_NEAR(svc.generate(completedAppointment(59, 100)).total, 100.0, 1e-9);
    EXPECT_NEAR(svc.generate(completedAppointment(12, 100)).total, 100.0, 1e-9);
}

TEST_F(BillingFixture, UnknownOrUncompletedAppointmentCannotBeBilled) {
    EXPECT_THROW(svc.generate(99), std::runtime_error);
    patients.save(Patient{1, "P", 30, "1"});
    doctors.save(Doctor{1, "D", "S", 100});
    appointments.save(Appointment{1, 1, 1, "2026-12-01", "10:00", AppointmentStatus::Scheduled});
    EXPECT_THROW(svc.generate(1), std::runtime_error);
}

TEST_F(BillingFixture, SameAppointmentCannotBeBilledTwice) {
    const int id = completedAppointment(30, 500);
    svc.generate(id);
    EXPECT_THROW(svc.generate(id), std::runtime_error);
}

TEST_F(BillingFixture, MissingPatientOrDoctorIsReported) {
    appointments.save(Appointment{1, 5, 5, "2026-12-01", "10:00", AppointmentStatus::Completed});
    EXPECT_THROW(svc.generate(1), std::runtime_error);
}

// ---- Payment gateway mocked ----
TEST_F(BillingFixture, SuccessfulPaymentMarksBillPaid) {
    const Bill b = svc.generate(completedAppointment(30, 500));
    EXPECT_CALL(gateway, charge(b.id, DoubleNear(500.0, 1e-9))).WillOnce(Return(true));
    EXPECT_TRUE(svc.pay(b.id));
    EXPECT_TRUE(svc.find(b.id)->paid);
}

TEST_F(BillingFixture, DeclinedPaymentLeavesBillUnpaid) {
    const Bill b = svc.generate(completedAppointment(30, 500));
    EXPECT_CALL(gateway, charge(_, _)).WillOnce(Return(false));
    EXPECT_FALSE(svc.pay(b.id));
    EXPECT_FALSE(svc.find(b.id)->paid);
}

TEST_F(BillingFixture, PaidBillIsNeverChargedTwice) {
    const Bill b = svc.generate(completedAppointment(30, 500));
    EXPECT_CALL(gateway, charge(_, _)).Times(1).WillOnce(Return(true));
    ASSERT_TRUE(svc.pay(b.id));
    EXPECT_THROW(svc.pay(b.id), std::runtime_error);
}

TEST_F(BillingFixture, PayingUnknownBillThrows) {
    EXPECT_THROW(svc.pay(123), std::runtime_error);
}
