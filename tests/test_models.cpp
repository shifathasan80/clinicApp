#include <gtest/gtest.h>

#include <stdexcept>

#include "clinic/models.hpp"

using namespace clinic;

TEST(ModelsTest, PatientCsvRoundTrip) {
    Patient p{3, "Rahim Uddin", 45, "01711000000"};
    Patient q = Patient::fromCsv(p.toCsv());
    EXPECT_EQ(q.id, 3);
    EXPECT_EQ(q.name, "Rahim Uddin");
    EXPECT_EQ(q.age, 45);
    EXPECT_EQ(q.phone, "01711000000");
}

TEST(ModelsTest, CommasInNamesAreSanitized) {
    Patient p{1, "Doe, John", 30, "123"};
    EXPECT_EQ(Patient::fromCsv(p.toCsv()).name, "Doe  John");
}

TEST(ModelsTest, DoctorCsvRoundTrip) {
    Doctor d{2, "Dr. Karim", "Cardiology", 750.5};
    Doctor e = Doctor::fromCsv(d.toCsv());
    EXPECT_EQ(e.specialty, "Cardiology");
    EXPECT_DOUBLE_EQ(e.fee, 750.5);
}

TEST(ModelsTest, AppointmentCsvRoundTripKeepsStatus) {
    Appointment a{5, 1, 2, "2026-12-01", "10:30", AppointmentStatus::Completed};
    Appointment b = Appointment::fromCsv(a.toCsv());
    EXPECT_EQ(b.date, "2026-12-01");
    EXPECT_EQ(b.time, "10:30");
    EXPECT_EQ(b.status, AppointmentStatus::Completed);
}

TEST(ModelsTest, BillCsvRoundTrip) {
    Bill b{1, 4, 500.0, 100.0, 400.0, true};
    Bill c = Bill::fromCsv(b.toCsv());
    EXPECT_EQ(c.appointmentId, 4);
    EXPECT_DOUBLE_EQ(c.total, 400.0);
    EXPECT_TRUE(c.paid);
}

TEST(ModelsTest, CorruptRecordsThrow) {
    EXPECT_THROW(Patient::fromCsv("1,OnlyName"), std::runtime_error);
    EXPECT_THROW(Patient::fromCsv("x,Name,30,123"), std::runtime_error);
    EXPECT_THROW(Doctor::fromCsv("1,Dr,Spec,notnumber"), std::runtime_error);
    EXPECT_THROW(Appointment::fromCsv("1,1,1,2026-01-01,10:00,Bogus"), std::runtime_error);
    EXPECT_THROW(Bill::fromCsv("1,2,3"), std::runtime_error);
}

TEST(ModelsTest, StatusStringConversion) {
    EXPECT_EQ(toString(AppointmentStatus::Scheduled), "Scheduled");
    EXPECT_EQ(toString(AppointmentStatus::Cancelled), "Cancelled");
    EXPECT_EQ(statusFromString("Completed"), AppointmentStatus::Completed);
}

TEST(ModelsTest, MoneyFormattingUsesTwoDecimals) {
    EXPECT_EQ(formatMoney(5), "5.00");
    EXPECT_EQ(formatMoney(12.345), "12.35");
}

TEST(ModelsTest, SplitKeepsTrailingEmptyField) {
    const auto parts = splitCsv("a,b,");
    ASSERT_EQ(parts.size(), 3u);
    EXPECT_EQ(parts[2], "");
    EXPECT_TRUE(splitCsv("").empty());
}

TEST(ModelsTest, UnknownStatusValueHasFallbackText) {
    EXPECT_EQ(toString(static_cast<AppointmentStatus>(99)), "Unknown");
}
