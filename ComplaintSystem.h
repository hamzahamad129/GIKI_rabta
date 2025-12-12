#ifndef COMPLAINTSYSTEM_H
#define COMPLAINTSYSTEM_H

#include <vector>
#include <string>
#include "Complaint.h"

using namespace std;

class ComplaintSystem {
public:
    ComplaintSystem();
    ~ComplaintSystem();

    void lodgeComplaint(string studentName, string description, string type);
    void resolveNext();
    void loadComplaints();
    void saveComplaints();
    bool isEmpty() const;
    void printAllComplaints() const; // Optional helper for debugging

private:
    vector<Complaint> heap;
    const string filename = "complaints.txt";
    int extractIdCounter = 1;

    void siftUp(int index);
    void siftDown(int index);
    int calculatePriority(string type);
};

#endif // COMPLAINTSYSTEM_H
