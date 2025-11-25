#pragma once

namespace UtilitiesPaymentSystem
{
    /**
     * @brief Набір констант для шляхів до файлів даних та логіну адміністратора.
     */
    class Constants
    {
    public:
        static constexpr const char* DATA_FILE_PATH = "data.txt";
        static constexpr const char* ADMIN_LOGIN_NAME = "Admin";
        static constexpr const char* ADMIN_PASSWORD = "1234";

    private:
        Constants() = delete;
    };

} // namespace UtilitiesPaymentSystem