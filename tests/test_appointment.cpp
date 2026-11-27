#include <gtest/gtest.h>

#include <stdexcept>

#include "clinic/services.hpp"
#include "mocks.hpp"

using namespace clinic;
using ::testing::_;
using ::testing::Field;
using ::testing::Return;
using ::testing::StrictMock;

class AppointmentFixture : public ::testing::Test {
protected:
    void SetUp() override {
        patients.save(Patient{1, "Alice", 30, "111"});
        patients.save(Patient{2, "Bob", 65, "222"});
        doctors.save(Doctor{1, "Dr. Karim", "Cardiology", 800});
        doctors.save(Doctor{2, "Dr. Sara", "Dermatology", 500});
    }

    InMemoryRepository<Patient> patients;
    InMemoryRepository<Doctor> doctors;
    InMemoryRepository<Appointment> appointments;
    AppointmentService svc{appointments, patients, doctors};
};

TEST_F(AppointmentFixture, BookingCreatesScheduledAppointment) {
    const Appointment a = svc.book(1, 1, "2026-12-01", "10:00");
    EXPECT_EQ(a.id, 1);
    EXPECT_EQ(a.status, AppointmentStatus::Scheduled);
    EXPECT_EQ(svc.find(1)->doctorId, 1);
}

TEST_F(AppointmentFixture, DoubleBookingSameDoctorSlotIsRejected) {
    svc.book(1, 1, "2026-12-01", "10:00");
    EXPECT_THROW(svc.book(2, 1, "2026-12-01", "10:00"), std::runtime_error);
}

TEST_F(AppointmentFixture, SameSlotWithDifferentDoctorIsAllowed) {
    svc.book(1, 1, "2026-12-01", "10:00");
    EXPECT_NO_THROW(svc.book(2, 2, "2026-12-01", "10:00"));
}

TEST_F(AppointmentFixture, CancelledSlotCanBeRebooked) {
    const Appointment first = svc.book(1, 1, "2026-12-01", "10:00");
    svc.cancel(first.id);
    EXPECT_NO_THROW(svc.book(2, 1, "2026-12-01", "10:00"));
}

TEST_F(AppointmentFixture, InvalidDateOrTimeIsRejected) {
    EXPECT_THROW(svc.book(1, 1, "01-12-2026", "10:00"), std::invalid_argument);
    EXPECT_THROW(svc.book(1, 1, "2026-12-01", "25:00"), std::invalid_argument);
}

TEST_F(AppointmentFixture, UnknownPatientOrDoctorIsRejected) {
    EXPECT_THROW(svc.book(99, 1, "2026-12-01", "10:00"), std::runtime_error);
    EXPECT_THROW(svc.book(1, 99, "2026-12-01", "10:00"), std::runtime_error);
}

TEST_F(AppointmentFixture, CancelAndCompleteChangeStatus) {
    const auto a = svc.book(1, 1, "2026-12-01", "10:00");
    const auto b = svc.book(2, 1, "2026-12-01", "11:00");
    svc.cancel(a.id);
    svc.complete(b.id);
    EXPECT_EQ(svc.find(a.id)->status, AppointmentStatus::Cancelled);
    EXPECT_EQ(svc.find(b.id)->status, AppointmentStatus::Completed);
}

TEST_F(AppointmentFixture, FinishedAppointmentsCannotBeChangedAgain) {
    const auto a = svc.book(1, 1, "2026-12-01", "10:00");
    svc.complete(a.id);
    EXPECT_THROW(svc.cancel(a.id), std::runtime_error);
    EXPECT_THROW(svc.complete(a.id), std::runtime_error);
}

TEST_F(AppointmentFixture, UnknownAppointmentThrows) {
    EXPECT_THROW(svc.cancel(42), std::runtime_error);
    EXPECT_THROW(svc.complete(42), std::runtime_error);
}

// ---- Observer pattern, verified with a mock observer ----
TEST_F(AppointmentFixture, ObserversAreNotifiedOfEveryEvent) {
    StrictMock<MockObserver> observer;
    svc.subscribe(&observer);
    EXPECT_CALL(observer, onEvent(Field(&AppointmentEvent::type, EventType::Booked))).Times(2);
    EXPECT_CALL(observer, onEvent(Field(&AppointmentEvent::type, EventType::Cancelled)));
    EXPECT_CALL(observer, onEvent(Field(&AppointmentEvent::type, EventType::Completed)));

    const auto a = svc.book(1, 1, "2026-12-01", "10:00");
    const auto b = svc.book(2, 1, "2026-12-01", "11:00");
    svc.cancel(a.id);
    svc.complete(b.id);
}

TEST_F(AppointmentFixture, FailedBookingSendsNoNotification) {
    StrictMock<MockObserver> observer;
    svc.subscribe(&observer);
    EXPECT_THROW(svc.book(99, 1, "2026-12-01", "10:00"), std::runtime_error);
}

TEST_F(AppointmentFixture, NullObserverIsIgnored) {
    svc.subscribe(nullptr);
    EXPECT_NO_THROW(svc.book(1, 1, "2026-12-01", "10:00"));
}

// ---- Repository mocked: isolates the service from the database ----
TEST(AppointmentServiceMockTest, UnknownPatientNeverTouchesAppointmentStorage) {
    StrictMock<MockRepository<Appointment>> appointments;
    StrictMock<MockRepository<Patient>> patients;
    StrictMock<MockRepository<Doctor>> doctors;
    EXPECT_CALL(patients, find(99)).WillOnce(Return(std::optional<Patient>{}));

    AppointmentService svc(appointments, patients, doctors);
    EXPECT_THROW(svc.book(99, 1, "2026-12-01", "10:00"), std::runtime_error);
}

TEST(AppointmentServiceMockTest, SuccessfulBookingSavesExactlyOnce) {
    StrictMock<MockRepository<Appointment>> appointments;
    StrictMock<MockRepository<Patient>> patients;
    StrictMock<MockRepository<Doctor>> doctors;
    EXPECT_CALL(patients, find(1)).WillOnce(Return(Patient{1, "A", 20, "1"}));
    EXPECT_CALL(doctors, find(1)).WillOnce(Return(Doctor{1, "D", "S", 100}));
    EXPECT_CALL(appointments, all()).WillOnce(Return(std::vector<Appointment>{}));
    EXPECT_CALL(appointments, nextId()).WillOnce(Return(7));
    EXPECT_CALL(appointments, save(Field(&Appointment::id, 7))).Times(1);

    AppointmentService svc(appointments, patients, doctors);
    EXPECT_EQ(svc.book(1, 1, "2026-12-01", "10:00").id, 7);
}
