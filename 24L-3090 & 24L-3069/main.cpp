// main.cpp — demonstrates all Q1, Q2, and Q3 functionality of the UserList module.

#include "UserList.h"
#include <iostream>

int main() {
    UserList ul;

    // =========================================================================
    // Q1 — Insert, Search, Delete, Print (UserID RBTree index)
    // =========================================================================

    // Insert users in non-sorted order to verify the DLL stays sorted by UserID.
    std::cout << "=== Q1: Inserting Users ===" << std::endl;
    ul.insertUser({3, "Mark",    "mark@email.com",    "WestIndies", "silver"});
    ul.insertUser({1, "Alice",   "alice@email.com",   "USA",        "platinum"});
    ul.insertUser({5, "Charlie", "charlie@email.com", "USA",        "new"});
    ul.insertUser({4, "Tom",     "tom@email.com",     "Morocco",    "regular"});
    ul.insertUser({2, "Bob",     "bob@email.com",     "UK",         "gold"});

    std::cout << "\n--- All Users (sorted by UserID) ---" << std::endl;
    ul.printAllUsers();

    std::cout << "\n--- Search User by ID=3 ---" << std::endl;
    ul.searchUser(3);

    std::cout << "\n--- Search non-existent User (ID=99) ---" << std::endl;
    ul.searchUser(99);

    std::cout << "\n--- Delete User ID=5 (Charlie) ---" << std::endl;
    ul.deleteUser(5);

    std::cout << "\n--- All Users after deletion ---" << std::endl;
    ul.printAllUsers();

    std::cout << "\n--- Search deleted User (ID=5) ---" << std::endl;
    ul.searchUser(5);

    // =========================================================================
    // Q2 — Indices on userName and email
    // =========================================================================

    std::cout << "\n=== Q2: Creating Name and Email Indices ===" << std::endl;
    ul.createNameIndex();
    ul.createEmailIndex();

    std::cout << "\n--- Search by Name 'Tom' (index active, O(log N)) ---" << std::endl;
    ul.searchByName("Tom");

    std::cout << "\n--- Search by Name 'Alice' (index active, O(log N)) ---" << std::endl;
    ul.searchByName("Alice");

    std::cout << "\n--- Search by Email 'bob@email.com' (index active, O(log N)) ---" << std::endl;
    ul.searchByEmail("bob@email.com");

    std::cout << "\n--- Display Indices ---" << std::endl;
    ul.displayIndices();

    std::cout << "\n--- Deleting Name Index ---" << std::endl;
    ul.deleteNameIndex();

    std::cout << "\n--- Search by Name 'Mark' (no index, O(N) DLL scan) ---" << std::endl;
    ul.searchByName("Mark");

    std::cout << "\n--- Display Indices (name index removed) ---" << std::endl;
    ul.displayIndices();

    // =========================================================================
    // Q3 — Group indices on Country and Type
    // =========================================================================

    std::cout << "\n=== Q3: Creating Country and Type Group Indices ===" << std::endl;
    ul.createCountryIndex();
    ul.createTypeIndex();

    std::cout << "\n--- Users from WestIndies ---" << std::endl;
    ul.listUsersByCountry("WestIndies");

    std::cout << "\n--- Users from Morocco ---" << std::endl;
    ul.listUsersByCountry("Morocco");

    std::cout << "\n--- Users from USA ---" << std::endl;
    ul.listUsersByCountry("USA");

    std::cout << "\n--- Users from UK ---" << std::endl;
    ul.listUsersByCountry("UK");

    std::cout << "\n--- Display Country Group Index ---" << std::endl;
    ul.displayCountryIndex();

    std::cout << "\n--- Users of type 'silver' ---" << std::endl;
    ul.listUsersByType("silver");

    std::cout << "\n--- Users of type 'platinum' ---" << std::endl;
    ul.listUsersByType("platinum");

    std::cout << "\n--- Display Type Group Index ---" << std::endl;
    ul.displayTypeIndex();

    std::cout << "\n--- Deleting Country Index ---" << std::endl;
    ul.deleteCountryIndex();

    std::cout << "\n--- Users from Morocco (no index, O(N) DLL scan) ---" << std::endl;
    ul.listUsersByCountry("Morocco");

    return 0;
}
