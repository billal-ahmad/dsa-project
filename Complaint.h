#ifndef COMPLAINT_H
#define COMPLAINT_H

#include <string>

struct Complaint {
    int complaintID;
    int userID;
    std::string text;
};

#endif // COMPLAINT_H
