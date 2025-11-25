#pragma once

#include "User.h"
#include "DataManager.h"

namespace UtilitiesPaymentSystem
{
    class Customer : public User
    {
    private:
        DataManager& dataManager;
        std::string customerFullName;

    public:
        Customer(const std::string& name, const std::string& password,
            DataManager& manager, const std::string& fullName);

        void ShowMenu() const override;

    private:
        void ViewDebts() const;
        void MakePayment() const;
        void ViewHistory() const;
        void TopUpBalance() const; // Новий метод поповнення

        // Допоміжний метод для проведення оплати конкретної суми
        void ProcessPayment(CustomerData* customer, double amountToPay, ServiceType specificService = ServiceType::TotalServices) const;
    };

} // namespace UtilitiesPaymentSystem