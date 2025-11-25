#pragma once

#include "User.h"
#include "DataManager.h"

namespace UtilitiesPaymentSystem
{
    /**
     * @brief Адміністратор системи.
     * * Має права на керування обліковими записами клієнтів (CRUD).
     */
    class Admin : public User
    {
    private:
        DataManager& dataManager;

    public:
        Admin(const std::string& name, const std::string& password, DataManager& manager);

        // Правило 1.3: Методи (public)
        void ShowMenu() const override;

    private:
        // Правило 1.3: Методи (private)
        void CreateAccount() const;
        void DeleteAccount() const;
        void UpdateDebt() const;
        void ViewAllAccounts() const;
    };

} // namespace UtilitiesPaymentSystem