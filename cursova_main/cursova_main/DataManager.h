#pragma once

#include <vector>
#include <string>
#include <algorithm> 
#include <ctime> // Для часу
#include "Shared.h"
#include "Constants.h"

using CustomerDataList = std::vector<UtilitiesPaymentSystem::CustomerData>;

namespace UtilitiesPaymentSystem
{
    class DataManager
    {
    private:
        CustomerDataList customerAccounts;
        const std::string dataFilePath = Constants::DATA_FILE_PATH;

    public:
        DataManager();

        bool LoadData();
        bool SaveData() const;

        CustomerData* FindCustomer(const std::string& fullName);
        bool AddCustomer(const CustomerData& newCustomer);
        bool DeleteCustomer(const std::string& fullName);
        const CustomerDataList& GetAllCustomers() const;

        // Допоміжний метод для отримання поточної дати
        std::string GetCurrentTimestamp() const;

    private:
        std::string ConvertServiceTypeToString(ServiceType type) const;
        ServiceType ConvertStringToServiceType(const std::string& str) const;
        void CalculateTotalDebt(CustomerData& customer) const;
    };

} // namespace UtilitiesPaymentSystem