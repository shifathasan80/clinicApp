#pragma once
#include <memory>
#include <string>

namespace clinic {

// STRATEGY (behavioral pattern): interchangeable discount rules.
class IDiscountStrategy {
public:
    virtual ~IDiscountStrategy() = default;
    virtual double discountFor(double amount) const = 0;
    virtual std::string name() const = 0;
};

class NoDiscount : public IDiscountStrategy {
public:
    double discountFor(double) const override { return 0.0; }
    std::string name() const override { return "none"; }
};

class SeniorDiscount : public IDiscountStrategy {  // age >= 60: 20%
public:
    double discountFor(double amount) const override { return amount * 0.20; }
    std::string name() const override { return "senior"; }
};

class ChildDiscount : public IDiscountStrategy {  // age < 12: 10%
public:
    double discountFor(double amount) const override { return amount * 0.10; }
    std::string name() const override { return "child"; }
};

class DiscountStrategyFactory {
public:
    static std::unique_ptr<IDiscountStrategy> forAge(int age);
};

}  // namespace clinic
