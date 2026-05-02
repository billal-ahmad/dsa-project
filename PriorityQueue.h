#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include "Complaint.h"
#include "UserList.h"
#include "RBTree.h"
#include <vector>
#include <list>
#include <iostream>

class PriorityQueue {
private:
    std::vector<Complaint*> heap;
    RBTree<int, std::list<Complaint*>> userIndex;
    UserList& userList;
    int nextComplaintID;

    int getPriority(int userID);
    void heapifyUp(int index);
    void heapifyDown(int index);
    int parent(int index) { return (index - 1) / 2; }
    int left(int index) { return 2 * index + 1; }
    int right(int index) { return 2 * index + 2; }
    bool compare(int i, int j); // true if i has higher priority than j

public:
    PriorityQueue(UserList& ul);
    void registerComplaint(int userID, const std::string& text);
    void serviceComplaint();
    void increasePriority(Complaint* comp);
    void displayComplaintsByUser(int userID);
    void printComplaintsByCountry(const std::string& country);
};

#endif // PRIORITYQUEUE_H
