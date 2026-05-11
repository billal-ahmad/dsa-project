// UserList.h — declares the UserList class.
// Stores user records in a sorted doubly linked list (std::list) and maintains
// multiple Red-Black Tree indices for O(log N) lookup on different fields.

#ifndef USERLIST_H
#define USERLIST_H

#include "User.h"
#include "RBTree.h"
#include <list>
#include <string>
#include <vector>
#include <iostream>

// Manages the collection of registered users.
// Primary storage is a std::list<User> kept sorted by UserID.
// A mandatory RBTree index on UserID enables O(log N) insert position lookup,
// search, and delete. Optional indices on userName, email, country, and type
// can be created and destroyed at runtime.
class UserList {
private:
    std::list<User> users;  // doubly linked list of user records, sorted by userID

    // Primary index — always maintained; maps userID to its DLL iterator.
    RBTree<int, std::list<User>::iterator> idIndex;

    // Optional single-value indices — map one field value to one DLL iterator.
    RBTree<std::string, std::list<User>::iterator> nameIndex;
    RBTree<std::string, std::list<User>::iterator> emailIndex;

    // Optional group indices — each key maps to a list of DLL iterators
    // because multiple users can share the same country or type.
    RBTree<std::string, std::list<std::list<User>::iterator>> countryIndex;
    RBTree<std::string, std::list<std::list<User>::iterator>> typeIndex;

    // Flags tracking which optional indices are currently active.
    bool hasNameIndex;
    bool hasEmailIndex;
    bool hasCountryIndex;
    bool hasTypeIndex;

public:
    UserList();

    // ── Q1: Basic CRUD on UserID ────────────────────────────────────────────

    // Inserts user into the DLL in sorted order using the RBTree index to
    // locate the insertion position in O(log N). Updates all active indices.
    void insertUser(const User& user);

    // Searches for a user by UserID via the RBTree index (O(log N))
    // and prints the matching record.
    void searchUser(int userID);

    // Deletes the user with the given UserID from the DLL and all active indices.
    void deleteUser(int userID);

    // Prints every user record in DLL order (ascending UserID).
    void printAllUsers();

    // ── Q2: Optional indices on userName and email ──────────────────────────

    // Builds the RBTree index on userName from the current DLL contents.
    void createNameIndex();

    // Destroys the userName index and frees its memory.
    void deleteNameIndex();

    // Searches by userName using the index if available (O(log N)),
    // otherwise falls back to a linear DLL scan (O(N)).
    void searchByName(const std::string& name);

    // Builds the RBTree index on email from the current DLL contents.
    void createEmailIndex();

    // Destroys the email index and frees its memory.
    void deleteEmailIndex();

    // Searches by email using the index if available (O(log N)),
    // otherwise falls back to a linear DLL scan (O(N)).
    void searchByEmail(const std::string& email);

    // Displays the contents of the userName and email indices.
    void displayIndices();

    // ── Q3: Group indices on country and type ───────────────────────────────

    // Builds the group RBTree index on country from the current DLL contents.
    void createCountryIndex();

    // Destroys the country group index and frees its memory.
    void deleteCountryIndex();

    // Lists all users belonging to the given country.
    // Uses the group index (O(log N) + O(k)) if available; O(N) otherwise.
    void listUsersByCountry(const std::string& country);

    // Prints the full contents of the country group index in sorted order.
    void displayCountryIndex();

    // Builds the group RBTree index on user type from the current DLL contents.
    void createTypeIndex();

    // Destroys the type group index and frees its memory.
    void deleteTypeIndex();

    // Lists all users belonging to the given type.
    // Uses the group index (O(log N) + O(k)) if available; O(N) otherwise.
    void listUsersByType(const std::string& type);

    // Prints the full contents of the type group index in sorted order.
    void displayTypeIndex();

    // ── Utility ─────────────────────────────────────────────────────────────

    // Returns the type string for the given userID, or "" if not found.
    std::string getUserType(int userID);

    // Returns a vector of all userIDs belonging to the given country.
    std::vector<int> getUserIDsByCountry(const std::string& country);
};

#endif // USERLIST_H
