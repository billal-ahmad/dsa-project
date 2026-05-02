#include "PriorityQueue.h"
#include <algorithm>

PriorityQueue::PriorityQueue(UserList& ul) : userList(ul), nextComplaintID(1) {}

int PriorityQueue::getPriority(int userID) {
    std::string type = userList.getUserType(userID);
    if (type == "platinum") return 5;
    if (type == "gold") return 4;
    if (type == "silver") return 3;
    if (type == "regular") return 2;
    if (type == "new") return 1;
    return 0;
}

bool PriorityQueue::compare(int i, int j) {
    int pri_i = getPriority(heap[i]->userID);
    int pri_j = getPriority(heap[j]->userID);
    if (pri_i != pri_j) return pri_i > pri_j;
    return heap[i]->complaintID < heap[j]->complaintID;
}

void PriorityQueue::heapifyUp(int index) {
    while (index > 0 && compare(index, parent(index))) {
        std::swap(heap[index], heap[parent(index)]);
        index = parent(index);
    }
}

void PriorityQueue::heapifyDown(int index) {
    int size = heap.size();
    while (true) {
        int leftChild = left(index);
        int rightChild = right(index);
        int largest = index;
        if (leftChild < size && compare(leftChild, largest)) largest = leftChild;
        if (rightChild < size && compare(rightChild, largest)) largest = rightChild;
        if (largest == index) break;
        std::swap(heap[index], heap[largest]);
        index = largest;
    }
}

void PriorityQueue::registerComplaint(int userID, const std::string& text) {
    // Insert complaint into heap based on user priority to maintain correct servicing order
    Complaint* comp = new Complaint{nextComplaintID++, userID, text};
    heap.push_back(comp);
    heapifyUp(heap.size() - 1);

    // Update userIndex
    std::list<Complaint*> lst;
    if (userIndex.search(userID, lst)) {
        lst.push_back(comp);
        userIndex.insert(userID, lst);
    } else {
        std::list<Complaint*> newList = {comp};
        userIndex.insert(userID, newList);
    }
}

void PriorityQueue::serviceComplaint() {
    // Remove and process the highest priority complaint to ensure efficient issue resolution
    if (heap.empty()) {
        std::cout << "No complaints to service." << std::endl;
        return;
    }
    Complaint* top = heap[0];
    std::cout << "Servicing complaint ID: " << top->complaintID << ", UserID: " << top->userID << ", Text: " << top->text << std::endl;

    // Remove from userIndex
    std::list<Complaint*> lst;
    if (userIndex.search(top->userID, lst)) {
        lst.remove(top);
        if (lst.empty()) {
            userIndex.remove(top->userID);
        } else {
            userIndex.insert(top->userID, lst);
        }
    }

    heap[0] = heap.back();
    heap.pop_back();
    if (!heap.empty()) heapifyDown(0);
    delete top;
}

void PriorityQueue::increasePriority(Complaint* comp) {
    // Find index
    auto it = std::find(heap.begin(), heap.end(), comp);
    if (it == heap.end()) return;
    int index = it - heap.begin();
    heapifyUp(index);
}

void PriorityQueue::displayComplaintsByUser(int userID) {
    // Retrieve and display complaints for a user using the group index for efficient access
    std::list<Complaint*> lst;
    if (userIndex.search(userID, lst)) {
        for (auto comp : lst) {
            std::cout << "Complaint ID: " << comp->complaintID << ", Text: " << comp->text << std::endl;
        }
    } else {
        std::cout << "No complaints for this user." << std::endl;
    }
}

void PriorityQueue::printComplaintsByCountry(const std::string& country) {
    // Combine country index from users with complaint index to efficiently list complaints by region
    auto userIDs = userList.getUserIDsByCountry(country);
    for (int uid : userIDs) {
        std::cout << "Complaints for UserID " << uid << ":" << std::endl;
        displayComplaintsByUser(uid);
    }
}
