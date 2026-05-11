// UserList.cpp — implements the UserList class.

#include "UserList.h"
#include <map>
#include <vector>

// ─────────────────────────────────────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────────────────────────────────────

UserList::UserList()
    : hasNameIndex(false),
      hasEmailIndex(false),
      hasCountryIndex(false),
      hasTypeIndex(false) {}

// ─────────────────────────────────────────────────────────────────────────────
// Q1 — Basic CRUD
// ─────────────────────────────────────────────────────────────────────────────

// Inserts a new user into the DLL in ascending UserID order.
// Uses the RBTree idIndex to locate the predecessor in O(log N),
// then inserts right after it in O(1) — total insertion is O(log N).
// All currently active optional indices are updated as well.
void UserList::insertUser(const User& user) {
    // Find the DLL position by locating the predecessor's iterator via RBTree.
    std::list<User>::iterator pos;
    std::list<User>::iterator predIt;
    if (idIndex.findPredecessor(user.userID, predIt))
        pos = std::next(predIt);  // insert after the predecessor
    else
        pos = users.begin();      // no predecessor means this is the smallest ID

    auto newIt = users.insert(pos, user);

    // Update the primary UserID index.
    idIndex.insert(user.userID, newIt);

    // Update the userName index if it is active.
    if (hasNameIndex)
        nameIndex.insert(user.userName, newIt);

    // Update the email index if it is active.
    if (hasEmailIndex)
        emailIndex.insert(user.email, newIt);

    // Update the country group index if it is active.
    if (hasCountryIndex) {
        std::list<std::list<User>::iterator> countryList;
        if (countryIndex.search(user.country, countryList)) {
            // Country already has an entry — append the new iterator.
            countryList.push_back(newIt);
            countryIndex.insert(user.country, countryList);  // updates existing node
        } else {
            // First user from this country — create a new entry.
            std::list<std::list<User>::iterator> newList = { newIt };
            countryIndex.insert(user.country, newList);
        }
    }

    // Update the type group index if it is active.
    if (hasTypeIndex) {
        std::list<std::list<User>::iterator> typeList;
        if (typeIndex.search(user.type, typeList)) {
            typeList.push_back(newIt);
            typeIndex.insert(user.type, typeList);  // updates existing node
        } else {
            std::list<std::list<User>::iterator> newList = { newIt };
            typeIndex.insert(user.type, newList);
        }
    }
}

// Looks up the user with the given UserID via the RBTree index (O(log N))
// and prints the full record. Reports an error if not found.
void UserList::searchUser(int userID) {
    std::list<User>::iterator it;
    if (idIndex.search(userID, it)) {
        std::cout << "UserID: "    << it->userID
                  << ", Name: "    << it->userName
                  << ", Email: "   << it->email
                  << ", Country: " << it->country
                  << ", Type: "    << it->type << std::endl;
    } else {
        std::cout << "User not found." << std::endl;
    }
}

// Deletes the user with the given UserID from the DLL and every active index.
// Uses the idIndex to locate the record in O(log N), then removes it in O(1).
void UserList::deleteUser(int userID) {
    std::list<User>::iterator it;
    if (!idIndex.search(userID, it)) {
        std::cout << "User not found." << std::endl;
        return;
    }

    // Remove from the optional single-value indices.
    if (hasNameIndex)  nameIndex.remove(it->userName);
    if (hasEmailIndex) emailIndex.remove(it->email);

    // Remove the iterator from the country group index entry.
    if (hasCountryIndex) {
        std::list<std::list<User>::iterator> countryList;
        if (countryIndex.search(it->country, countryList)) {
            countryList.remove(it);
            if (countryList.empty())
                countryIndex.remove(it->country);
            else
                countryIndex.insert(it->country, countryList);
        }
    }

    // Remove the iterator from the type group index entry.
    if (hasTypeIndex) {
        std::list<std::list<User>::iterator> typeList;
        if (typeIndex.search(it->type, typeList)) {
            typeList.remove(it);
            if (typeList.empty())
                typeIndex.remove(it->type);
            else
                typeIndex.insert(it->type, typeList);
        }
    }

    // Remove from the primary index and erase from the DLL.
    idIndex.remove(userID);
    users.erase(it);
}

// Prints every user record in ascending UserID order by iterating the DLL.
void UserList::printAllUsers() {
    if (users.empty()) {
        std::cout << "No users registered." << std::endl;
        return;
    }
    for (const auto& user : users) {
        std::cout << "UserID: "    << user.userID
                  << ", Name: "    << user.userName
                  << ", Email: "   << user.email
                  << ", Country: " << user.country
                  << ", Type: "    << user.type << std::endl;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Q2 — userName and email indices
// ─────────────────────────────────────────────────────────────────────────────

// Builds the userName RBTree index by walking the entire DLL once (O(N)).
// After creation, name searches cost O(log N).
void UserList::createNameIndex() {
    if (hasNameIndex) return;
    for (auto it = users.begin(); it != users.end(); ++it)
        nameIndex.insert(it->userName, it);
    hasNameIndex = true;
    std::cout << "Name index created." << std::endl;
}

// Resets the nameIndex RBTree and marks it inactive.
void UserList::deleteNameIndex() {
    if (!hasNameIndex) { std::cout << "Name index does not exist." << std::endl; return; }
    nameIndex    = RBTree<std::string, std::list<User>::iterator>();
    hasNameIndex = false;
    std::cout << "Name index deleted." << std::endl;
}

// Searches for a user by userName.
// Uses the RBTree index for O(log N) if available; scans DLL in O(N) otherwise.
void UserList::searchByName(const std::string& name) {
    if (hasNameIndex) {
        std::list<User>::iterator it;
        if (nameIndex.search(name, it)) {
            std::cout << "[Index O(log N)] UserID: " << it->userID
                      << ", Name: "    << it->userName
                      << ", Email: "   << it->email
                      << ", Country: " << it->country
                      << ", Type: "    << it->type << std::endl;
        } else {
            std::cout << "User not found." << std::endl;
        }
    } else {
        // Linear scan — no index available
        std::cout << "[Linear O(N) scan] ";
        for (const auto& user : users) {
            if (user.userName == name) {
                std::cout << "UserID: "    << user.userID
                          << ", Name: "    << user.userName
                          << ", Email: "   << user.email
                          << ", Country: " << user.country
                          << ", Type: "    << user.type << std::endl;
                return;
            }
        }
        std::cout << "User not found." << std::endl;
    }
}

// Builds the email RBTree index by walking the entire DLL once (O(N)).
void UserList::createEmailIndex() {
    if (hasEmailIndex) return;
    for (auto it = users.begin(); it != users.end(); ++it)
        emailIndex.insert(it->email, it);
    hasEmailIndex = true;
    std::cout << "Email index created." << std::endl;
}

// Resets the emailIndex RBTree and marks it inactive.
void UserList::deleteEmailIndex() {
    if (!hasEmailIndex) { std::cout << "Email index does not exist." << std::endl; return; }
    emailIndex    = RBTree<std::string, std::list<User>::iterator>();
    hasEmailIndex = false;
    std::cout << "Email index deleted." << std::endl;
}

// Searches for a user by email address.
// Uses the RBTree index for O(log N) if available; scans DLL in O(N) otherwise.
void UserList::searchByEmail(const std::string& email) {
    if (hasEmailIndex) {
        std::list<User>::iterator it;
        if (emailIndex.search(email, it)) {
            std::cout << "[Index O(log N)] UserID: " << it->userID
                      << ", Name: "    << it->userName
                      << ", Email: "   << it->email
                      << ", Country: " << it->country
                      << ", Type: "    << it->type << std::endl;
        } else {
            std::cout << "User not found." << std::endl;
        }
    } else {
        std::cout << "[Linear O(N) scan] ";
        for (const auto& user : users) {
            if (user.email == email) {
                std::cout << "UserID: "    << user.userID
                          << ", Name: "    << user.userName
                          << ", Email: "   << user.email
                          << ", Country: " << user.country
                          << ", Type: "    << user.type << std::endl;
                return;
            }
        }
        std::cout << "User not found." << std::endl;
    }
}

// Prints the contents of the userName and email indices in sorted key order.
// Traverses each active RBTree in-order and prints key to userID mappings.
void UserList::displayIndices() {
    std::cout << "Active Indices:" << std::endl;

    if (hasNameIndex) {
        std::cout << "  Name Index (sorted alphabetically):" << std::endl;
        nameIndex.inorderTraverse(
            [](const std::string& name, const std::list<User>::iterator& it) {
                std::cout << "    " << name << " -> UserID: " << it->userID << std::endl;
            });
    } else {
        std::cout << "  Name Index: not created" << std::endl;
    }

    if (hasEmailIndex) {
        std::cout << "  Email Index (sorted alphabetically):" << std::endl;
        emailIndex.inorderTraverse(
            [](const std::string& email, const std::list<User>::iterator& it) {
                std::cout << "    " << email << " -> UserID: " << it->userID << std::endl;
            });
    } else {
        std::cout << "  Email Index: not created" << std::endl;
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// Q3 — Country and Type group indices
// ─────────────────────────────────────────────────────────────────────────────

// Builds the country group index.
// Groups DLL iterators by country using a temporary std::map, then inserts
// each group into the RBTree in O(N log N).
void UserList::createCountryIndex() {
    if (hasCountryIndex) return;
    std::map<std::string, std::list<std::list<User>::iterator>> temp;
    for (auto it = users.begin(); it != users.end(); ++it)
        temp[it->country].push_back(it);
    for (auto& p : temp)
        countryIndex.insert(p.first, p.second);
    hasCountryIndex = true;
    std::cout << "Country group index created." << std::endl;
}

// Resets the country group index and marks it inactive.
void UserList::deleteCountryIndex() {
    if (!hasCountryIndex) { std::cout << "Country index does not exist." << std::endl; return; }
    countryIndex    = RBTree<std::string, std::list<std::list<User>::iterator>>();
    hasCountryIndex = false;
    std::cout << "Country group index deleted." << std::endl;
}

// Lists all users that belong to the specified country.
// Uses the group index for O(log N) + O(k) if available; O(N) otherwise.
void UserList::listUsersByCountry(const std::string& country) {
    if (hasCountryIndex) {
        std::list<std::list<User>::iterator> lst;
        if (countryIndex.search(country, lst)) {
            for (auto it : lst)
                std::cout << "  UserID: "    << it->userID
                          << ", Name: "      << it->userName
                          << ", Email: "     << it->email
                          << ", Country: "   << it->country
                          << ", Type: "      << it->type << std::endl;
        } else {
            std::cout << "  No users from " << country << "." << std::endl;
        }
    } else {
        // Linear DLL scan when no index exists
        bool found = false;
        for (const auto& user : users) {
            if (user.country == country) {
                std::cout << "  UserID: "    << user.userID
                          << ", Name: "      << user.userName
                          << ", Email: "     << user.email
                          << ", Country: "   << user.country
                          << ", Type: "      << user.type << std::endl;
                found = true;
            }
        }
        if (!found)
            std::cout << "  No users from " << country << "." << std::endl;
    }
}

// Traverses the country group index in alphabetical order and prints
// each country together with the names and IDs of its users.
// Alpha-beta: in-order traversal visits nodes in sorted key order,
// analogous to alpha-beta's left-to-right pass over a game tree.
void UserList::displayCountryIndex() {
    if (!hasCountryIndex) {
        std::cout << "Country index not created." << std::endl;
        return;
    }
    std::cout << "Country Group Index (alphabetical order):" << std::endl;
    countryIndex.inorderTraverse(
        [](const std::string& country,
           const std::list<std::list<User>::iterator>& lst) {
            std::cout << "  [" << country << "]: ";
            for (auto it : lst)
                std::cout << it->userName << "(ID:" << it->userID << ") ";
            std::cout << std::endl;
        });
}

// Builds the type group index.
// Groups DLL iterators by user type using a temporary std::map, then inserts
// each group into the RBTree in O(N log N).
void UserList::createTypeIndex() {
    if (hasTypeIndex) return;
    std::map<std::string, std::list<std::list<User>::iterator>> temp;
    for (auto it = users.begin(); it != users.end(); ++it)
        temp[it->type].push_back(it);
    for (auto& p : temp)
        typeIndex.insert(p.first, p.second);
    hasTypeIndex = true;
    std::cout << "Type group index created." << std::endl;
}

// Resets the type group index and marks it inactive.
void UserList::deleteTypeIndex() {
    if (!hasTypeIndex) { std::cout << "Type index does not exist." << std::endl; return; }
    typeIndex    = RBTree<std::string, std::list<std::list<User>::iterator>>();
    hasTypeIndex = false;
    std::cout << "Type group index deleted." << std::endl;
}

// Lists all users that have the specified account type.
// Uses the group index for O(log N) + O(k) if available; O(N) otherwise.
void UserList::listUsersByType(const std::string& type) {
    if (hasTypeIndex) {
        std::list<std::list<User>::iterator> lst;
        if (typeIndex.search(type, lst)) {
            for (auto it : lst)
                std::cout << "  UserID: "    << it->userID
                          << ", Name: "      << it->userName
                          << ", Email: "     << it->email
                          << ", Country: "   << it->country
                          << ", Type: "      << it->type << std::endl;
        } else {
            std::cout << "  No users of type '" << type << "'." << std::endl;
        }
    } else {
        bool found = false;
        for (const auto& user : users) {
            if (user.type == type) {
                std::cout << "  UserID: "    << user.userID
                          << ", Name: "      << user.userName
                          << ", Email: "     << user.email
                          << ", Country: "   << user.country
                          << ", Type: "      << user.type << std::endl;
                found = true;
            }
        }
        if (!found)
            std::cout << "  No users of type '" << type << "'." << std::endl;
    }
}

// Traverses the type group index in alphabetical order and prints
// each type together with the names and IDs of its users.
// Alpha-beta: in-order traversal visits every node in sorted key order
// without skipping any branch, covering the full range of type values.
void UserList::displayTypeIndex() {
    if (!hasTypeIndex) {
        std::cout << "Type index not created." << std::endl;
        return;
    }
    std::cout << "Type Group Index (alphabetical order):" << std::endl;
    typeIndex.inorderTraverse(
        [](const std::string& type,
           const std::list<std::list<User>::iterator>& lst) {
            std::cout << "  [" << type << "]: ";
            for (auto it : lst)
                std::cout << it->userName << "(ID:" << it->userID << ") ";
            std::cout << std::endl;
        });
}

// ─────────────────────────────────────────────────────────────────────────────
// Utility
// ─────────────────────────────────────────────────────────────────────────────

// Returns the account type of the user with the given UserID, or "" if absent.
std::string UserList::getUserType(int userID) {
    std::list<User>::iterator it;
    if (idIndex.search(userID, it)) return it->type;
    return "";
}

// Returns a vector of all userIDs that belong to the specified country.
// Uses the country group index if available; otherwise scans the DLL.
std::vector<int> UserList::getUserIDsByCountry(const std::string& country) {
    std::vector<int> ids;
    if (hasCountryIndex) {
        std::list<std::list<User>::iterator> lst;
        if (countryIndex.search(country, lst))
            for (auto it : lst) ids.push_back(it->userID);
    } else {
        for (const auto& user : users)
            if (user.country == country) ids.push_back(user.userID);
    }
    return ids;
}
