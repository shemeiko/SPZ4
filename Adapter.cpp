#include <iostream>
#include <memory>
#include <string>

// Target (client interface)
class PaymentTarget {
public:
    virtual ~PaymentTarget() = default;
    // client's pay method
    virtual std::string pay(double amount) = 0;
    // client's pay method 2
    virtual void pay(double amount, std::string& ec) {
        // logic
        ec = "OK";
    }
    // Get the current provider name
    virtual std::string GetProviderName() const = 0;
};

// Common interface for payment providers
class PaymentProvider {
public:
    PaymentProvider(std::string&& providerName) : paymentProvider(providerName) {}
    virtual ~PaymentProvider() = default;
    // specific payment declaration
    virtual std::string specificPay(double amount) = 0;
    // Get provider's name
    std::string GetProviderName() { return paymentProvider; }
private:
    // Provider's name
    std::string paymentProvider;
};

// Adaptee
class PayPalProvider : public PaymentProvider {
public:
    PayPalProvider() : PaymentProvider("PayPal") {}
    // specific payment implementation
    std::string specificPay(double amount) override {
        return amount > 0 ? "OK" : "FAILED";
    }

private:
};

class LiqPayProvider : public PaymentProvider {
public:
    LiqPayProvider() : PaymentProvider("LiqPay") {}
    // specific payment implementation
    std::string specificPay(double amount) override {
        return amount > 0 ? "OK" : "FAILED";
    }
};

class StripeProvider : public PaymentProvider {
public:
    StripeProvider() : PaymentProvider("Stripe") {}
    // specific payment implementation
    std::string specificPay(double amount) override {
        return amount > 0 ? "OK" : "FAILED";
    }
};

// Adapter
class PaymentAdapter : public PaymentTarget {
public:
    PaymentAdapter() = default;
    PaymentAdapter(const PaymentAdapter&) = delete;
    PaymentAdapter& operator=(const PaymentAdapter&) = delete;

    // set new provider
    void SetProvider(std::unique_ptr<PaymentProvider> provider) {
        paymentProvider = std::move(provider);
    }

    // get name of the provider
    std::string GetProviderName() const override { return paymentProvider->GetProviderName(); }
   
    // client's pay method implementation
    std::string pay(double amount) override {
        return paymentProvider->specificPay(amount);
    }

    // client's pay method implementation with error
    void pay(double amount, std::string& ec) {
        ec = paymentProvider->specificPay(amount);
    }

private:
    std::unique_ptr<PaymentProvider> paymentProvider;
};

void ClientCode(PaymentTarget& payment) {
    double amount = 100.4;
    std::string result = payment.pay(amount);
    if (result == "OK") {
        std::cout << payment.GetProviderName() << ": Payment [" << std::to_string(amount) << "] has been handled successfully" << '\n';
    }
}

int main() {
    std::unique_ptr<PaymentAdapter> adapter = std::make_unique<PaymentAdapter>();

    auto paypal = std::make_unique<PayPalProvider>();
    adapter->SetProvider(std::move(paypal));
    ClientCode(*adapter);

    auto liqpay = std::make_unique<LiqPayProvider>();
    adapter->SetProvider(std::move(liqpay));
    ClientCode(*adapter);

    auto stripe = std::make_unique<StripeProvider>();
    adapter->SetProvider(std::move(stripe));
    ClientCode(*adapter);

    return 0;
}