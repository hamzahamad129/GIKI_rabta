#ifndef COMPLAINT_H
#define COMPLAINT_H

#include <string>
using namespace std;

struct Complaint {
    int id;
    string studentName;
    string description;
    string type; // Electricity, Plumbing, WiFi, Emergency
    int priorityScore;

    // Default constructor
    Complaint() : id(0), priorityScore(0) {}

    // Parameterized constructor
    Complaint(int id, string name, string desc, string type, int score)
        : id(id), studentName(name), description(desc), type(type), priorityScore(score) {}
};

#endif // COMPLAINT_H
