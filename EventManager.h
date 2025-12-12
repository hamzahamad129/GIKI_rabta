#ifndef EVENTMANAGER_H
#define EVENTMANAGER_H

#include "Event.h"
#include <string>

using namespace std;

class EventManager {
public:
    EventManager();
    ~EventManager();

    void addEvent(string title, string date, string description);
    void viewEvents(); // Interactive viewer for students
    void loadEvents();
    void saveEvents();

private:
    EventNode* head;
    EventNode* tail;
    const string filename = "events.txt";

    void clearList();
};

#endif // EVENTMANAGER_H
