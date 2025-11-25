#pragma once

#include <string>
#include "Shared.h" 

namespace UtilitiesPaymentSystem
{
    /**
     * @brief Базовий клас для користувачів системи.
     * * Містить основні дані для входу в систему.
     */
    class User
    {
    protected:
        std::string loginName;
        std::string loginPassword;

    public:
        User(const std::string& name, const std::string& password);
        virtual ~User() = default;

        /**
         * @brief Перевіряє, чи відповідає наданий пароль паролю користувача.
         *
         * @param password Пароль для перевірки.
         * @return true, якщо паролі збігаються, false - інакше.
         */
        bool CheckPassword(const std::string& password) const;

        /**
         * @brief Повертає ім'я користувача.
         *
         * @return Ім'я користувача (логін).
         */
        std::string GetLoginName() const;

        /**
         * @brief Виконує основну логіку після входу користувача.
         */
        virtual void ShowMenu() const = 0;
    };

} // namespace UtilitiesPaymentSystem