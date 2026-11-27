#include <gtest/gtest.h>

#include <stdexcept>

#include "clinic/services.hpp"

using namespace clinic;

TEST(PatientServiceTest, AddAssignsSequentialIds) {
    InMemoryRepository<Patient> repo;
    PatientService svc(repo);
    EXPECT_EQ(svc.add("Alice", 30, "111").id, 1);
    EXPECT_EQ(svc.add("Bob", 41, "222").id, 2);
    EXPECT_EQ(svc.list().size(), 2u);
    EXPECT_EQ(svc.find(2)->name, "Bob");
}

TEST(PatientServiceTest, RejectsInvalidInput) {
    InMemoryRepository<Patient> repo;
    PatientService svc(repo);
    EXPECT_THROW(svc.add("", 30, "111"), std::invalid_argument);
    EXPECT_THROW(svc.add("   ", 30, "111"), std::invalid_argument);
    EXPECT_THROW(svc.add("A", -1, "111"), std::invalid_argument);
    EXPECT_THROW(svc.add("A", 121, "111"), std::invalid_argument);
    EXPECT_THROW(svc.add("A", 30, ""), std::invalid_argument);
    EXPECT_TRUE(svc.list().empty());
}

TEST(PatientServiceTest, AgeBoundariesAreAccepted) {
    InMemoryRepository<Patient> repo;
    PatientService svc(repo);
    EXPECT_NO_THROW(svc.add("Newborn", 0, "1"));
    EXPECT_NO_THROW(svc.add("Oldest", 120, "2"));
}

TEST(DoctorServiceTest, AddAndFind) {
    InMemoryRepository<Doctor> repo;
    DoctorService svc(repo);
    const Doctor d = svc.add("Dr. Karim", "Cardiology", 800.0);
    EXPECT_EQ(d.id, 1);
    EXPECT_EQ(svc.find(1)->specialty, "Cardiology");
    EXPECT_EQ(svc.list().size(), 1u);
}

TEST(DoctorServiceTest, RejectsInvalidInput) {
    InMemoryRepository<Doctor> repo;
    DoctorService svc(repo);
    EXPECT_THROW(svc.add("", "Spec", 100), std::invalid_argument);
    EXPECT_THROW(svc.add("Dr", "", 100), std::invalid_argument);
    EXPECT_THROW(svc.add("Dr", "Spec", 0), std::invalid_argument);
    EXPECT_THROW(svc.add("Dr", "Spec", -5), std::invalid_argument);
}
