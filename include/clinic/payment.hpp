#pragma once
#include <memory>
#include <string>

namespace clinic {

// Target interface used by BillingService.
class IPaymentGateway {
public:
    virtual ~IPaymentGateway() = default;
    virtual bool charge(int billId, double amount) = 0;
    virtual std::string name() const = 0;
};

class CashGateway : public IPaymentGateway {
public:
    bool charge(int billId, double amount) override;
    std::string name() const override { return "cash"; }
};

// Stand-in for a third-party card/network library with an incompatible API
// (amounts in cents, string reference, 0 = success). Virtual so tests can mock it.
class ExternalCardProcessor {
public:
    virtual ~ExternalCardProcessor() = default;
    virtual int chargeCents(const std::string& reference, long cents);
};

// ADAPTER (structural pattern): makes ExternalCardProcessor usable as IPaymentGateway.
class CardGatewayAdapter : public IPaymentGateway {
public:
    explicit CardGatewayAdapter(std::unique_ptr<ExternalCardProcessor> processor);
    bool charge(int billId, double amount) override;
    std::string name() const override { return "card"; }

private:
    std::unique_ptr<ExternalCardProcessor> processor_;
};

// FACTORY (creational pattern): callers ask for a gateway by name.
class PaymentGatewayFactory {
public:
    static std::unique_ptr<IPaymentGateway> create(const std::string& type);
};

}  // namespace clinic
