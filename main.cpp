#include "UserList.h"
#include "PriorityQueue.h"
#include <iostream>

int main() {
    UserList ul;
    PriorityQueue pq(ul);

    // Sample users
    ul.insertUser({1, "Alice", "alice@email.com", "USA", "platinum"});
    ul.insertUser({2, "Bob", "bob@email.com", "UK", "gold"});
    ul.insertUser({3, "Charlie", "charlie@email.com", "USA", "silver"});

    // Create indices
    ul.createNameIndex();
    ul.createEmailIndex();
    ul.createCountryIndex();
    ul.createTypeIndex();

    // Register complaints
    pq.registerComplaint(1, "Login issue");
    pq.registerComplaint(2, "Payment error");
    pq.registerComplaint(3, "App crash");

    std::cout << "All users:" << std::endl;
    ul.printAllUsers();

    std::cout << "\nSearch by name 'Alice':" << std::endl;
    ul.searchByName("Alice");

    std::cout << "\nUsers from USA:" << std::endl;
    ul.listUsersByCountry("USA");

    std::cout << "\nComplaints by User 1:" << std::endl;
    pq.displayComplaintsByUser(1);

    std::cout << "\nServicing complaint:" << std::endl;
    pq.serviceComplaint();

    std::cout << "\nComplaints by country USA:" << std::endl;
    pq.printComplaintsByCountry("USA");

    return 0;
}
