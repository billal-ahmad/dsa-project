#ifndef USER_H
#define USER_H

#include <string>

struct User {
    int userID;
    std::string userName;
    std::string email;
    std::string country;
    std::string type; // platinum, gold, silver, regular, new
};

#endif // USER_H
