#ifndef USERLIST_H
#define USERLIST_H

#include "User.h"
#include "RBTree.h"
#include <list>
#include <string>
#include <vector>
#include <iostream>

class UserList {
private:
    std::list<User> users;
    RBTree<int, std::list<User>::iterator> idIndex;
    RBTree<std::string, std::list<User>::iterator> nameIndex;
    RBTree<std::string, std::list<User>::iterator> emailIndex;
    RBTree<std::string, std::list<std::list<User>::iterator>> countryIndex;
    RBTree<std::string, std::list<std::list<User>::iterator>> typeIndex;

    bool hasNameIndex;
    bool hasEmailIndex;
    bool hasCountryIndex;
    bool hasTypeIndex;

public:
    UserList();
    void insertUser(const User& user);
    void searchUser(int userID);
    void deleteUser(int userID);
    void printAllUsers();

    void createNameIndex();
    void deleteNameIndex();
    void searchByName(const std::string& name);

    void createEmailIndex();
    void deleteEmailIndex();
    void searchByEmail(const std::string& email);

    void displayIndices();

    void createCountryIndex();
    void deleteCountryIndex();
    void listUsersByCountry(const std::string& country);
    void displayCountryIndex();

    void createTypeIndex();
    void deleteTypeIndex();
    void listUsersByType(const std::string& type);
    void displayTypeIndex();

    std::string getUserType(int userID);
    std::vector<int> getUserIDsByCountry(const std::string& country);
};

#endif // USERLIST_H
