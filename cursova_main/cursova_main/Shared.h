#pragma once

#include <string>
#include <vector>
#include <map>

namespace UtilitiesPaymentSystem
{
    enum class ServiceType
    {
        Electricity,
        Gas,
        Water,
        Heating,
        Garbage,
        TotalServices
    };

    struct ServiceInfo
    {
        double currentDebt = 0.0;
        double lastMonthCharge = 0.0;
    };

    struct Transaction
    {
        std::string date;
        std::string description;
        double amount;
        double balanceAfter = 0.0; // *** НОВЕ ПОЛЕ: Баланс після операції ***
    };

    struct CustomerData
    {
        std::string fullName;
        std::string address;
        std::string password;
        double totalDebt = 0.0;
        double balance = 0.0;

        std::map<ServiceType, ServiceInfo> serviceDebts;
        std::vector<Transaction> history;
    };

} // namespace UtilitiesPaymentSystem