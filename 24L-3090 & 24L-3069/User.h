// User.h — defines the User class representing a registered customer.

#ifndef USER_H
#define USER_H

#include <string>

// Holds all profile data for a single registered user.
class User {
public:
    int         userID;    // system-assigned unique identifier
    std::string userName;  // unique display name chosen by the user
    std::string email;     // unique email address
    std::string country;   // country of origin
    std::string type;      // account tier: platinum, gold, silver, regular, or new
};

#endif // USER_H
