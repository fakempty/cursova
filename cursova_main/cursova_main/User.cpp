#include "User.h"

using namespace std;

namespace UtilitiesPaymentSystem
{
    User::User(const string& name, const string& password)
        : loginName(name), loginPassword(password)
    {
    }

    bool User::CheckPassword(const string& password) const
    {
        return loginPassword == password;
    }

    string User::GetLoginName() const
    {
        return loginName;
    }

} // namespace UtilitiesPaymentSystem