#include "clinic/discount.hpp"

namespace clinic {

std::unique_ptr<IDiscountStrategy> DiscountStrategyFactory::forAge(int age) {
    if (age >= 60) {
        return std::make_unique<SeniorDiscount>();
    }
    if (age < 12) {
        return std::make_unique<ChildDiscount>();
    }
    return std::make_unique<NoDiscount>();
}

}  // namespace clinic
