#ifndef EVENT_H
#define EVENT_H

#include <string>
#include <vector>

using namespace std;

struct Event {
    string title;
    string date;
    string description;
    vector<string> comments;

    Event() {}
    Event(string t, string d, string desc) : title(t), date(d), description(desc) {}
};

struct EventNode {
    Event data;
    EventNode* next;
    EventNode* prev;

    EventNode(Event e) : data(e), next(nullptr), prev(nullptr) {}
};

#endif // EVENT_H
