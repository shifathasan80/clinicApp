#include "clinic/payment.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace clinic {

bool CashGateway::charge(int /*billId*/, double amount) { return amount > 0.0; }

int ExternalCardProcessor::chargeCents(const std::string& reference, long cents) {
    // Simulated network call: succeeds for a non-empty reference and a sane amount.
    if (reference.empty() || cents <= 0 || cents > 100000000L) {
        return 1;
    }
    return 0;
}

CardGatewayAdapter::CardGatewayAdapter(std::unique_ptr<ExternalCardProcessor> processor)
    : processor_(std::move(processor)) {
    if (!processor_) {
        throw std::invalid_argument("Card processor must not be null");
    }
}

bool CardGatewayAdapter::charge(int billId, double amount) {
    const long cents = std::lround(amount * 100.0);
    return processor_->chargeCents("BILL-" + std::to_string(billId), cents) == 0;
}

std::unique_ptr<IPaymentGateway> PaymentGatewayFactory::create(const std::string& type) {
    if (type == "cash") {
        return std::make_unique<CashGateway>();
    }
    if (type == "card") {
        return std::make_unique<CardGatewayAdapter>(std::make_unique<ExternalCardProcessor>());
    }
    throw std::invalid_argument("Unknown payment gateway: " + type);
}

}  // namespace clinic
