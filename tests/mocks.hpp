#pragma once
#include <gmock/gmock.h>

#include <optional>
#include <string>
#include <vector>

#include "clinic/observer.hpp"
#include "clinic/payment.hpp"
#include "clinic/repository.hpp"

// Mock of the persistence layer (database). Works for every entity type.
template <typename T>
class MockRepository : public clinic::IRepository<T> {
public:
    MOCK_METHOD(int, nextId, (), (override));
    MOCK_METHOD(void, save, (const T&), (override));
    MOCK_METHOD(std::optional<T>, find, (int), (const, override));
    MOCK_METHOD(std::vector<T>, all, (), (const, override));
};

// Mock of the payment dependency.
class MockGateway : public clinic::IPaymentGateway {
public:
    MOCK_METHOD(bool, charge, (int, double), (override));
    MOCK_METHOD(std::string, name, (), (const, override));
};

// Mock of the third-party network library.
class MockCardProcessor : public clinic::ExternalCardProcessor {
public:
    MOCK_METHOD(int, chargeCents, (const std::string&, long), (override));
};

// Mock observer.
class MockObserver : public clinic::IAppointmentObserver {
public:
    MOCK_METHOD(void, onEvent, (const clinic::AppointmentEvent&), (override));
};
