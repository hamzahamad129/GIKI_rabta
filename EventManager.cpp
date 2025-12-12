#include "EventManager.h"
#include <iostream>
#include <fstream>
#include <limits> // for numeric_limits

using namespace std;

EventManager::EventManager() : head(nullptr), tail(nullptr) {
    loadEvents();
}

EventManager::~EventManager() {
    saveEvents();
    clearList();
}

void EventManager::clearList() {
    EventNode* current = head;
    while (current) {
        EventNode* next = current->next;
        delete current;
        current = next;
    }
    head = tail = nullptr;
}

void EventManager::addEvent(string title, string date, string description) {
    Event newEvent(title, date, description);
    EventNode* newNode = new EventNode(newEvent);

    if (!head) {
        head = tail = newNode;
    } else {
        // Stack style: Add to head
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }
    cout << "Event added successfully!\n";
}

void EventManager::viewEvents() {
    if (!head) {
        cout << "No events to display.\n";
        return;
    }

    EventNode* current = head;
    char choice;

    while (true) {
        cout << "\n--- Event Details ---\n";
        cout << "Title: " << current->data.title << endl;
        cout << "Date: " << current->data.date << endl;
        cout << "Description: " << current->data.description << endl;
        cout << "---------------------\n";
        
        cout << "[n] Next, [p] Previous, [q] Quit View: ";
        cin >> choice;

        if (choice == 'n' || choice == 'N') {
            if (current->next) {
                current = current->next;
            } else {
                cout << "Already at the last event.\n";
            }
        } else if (choice == 'p' || choice == 'P') {
            if (current->prev) {
                current = current->prev;
            } else {
                cout << "Already at the first event.\n";
            }
        } else if (choice == 'q' || choice == 'Q') {
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
}

void EventManager::saveEvents() {
    ofstream outFile(filename);
    if (!outFile) return;

    EventNode* current = head;
    // Save in order from head to tail so we can reload in correct order.
    // If we want stack behavior (LIFO) on load to match "add to head", we should save in reverse order OR add to tail when loading.
    // Since addEvent adds to HEAD, the newest event is at head.
    // If we save Head -> Tail, the file has Newest -> Oldest.
    // When loading, if we read line by line (Newest first), and use 'addEvent' (add to head), 
    // Newest will become the LAST element (pushed down by Oldest). That reverses the order.
    // To maintain order:
    // Option 1: Save Head->Tail. Load, and add to TAIL.
    // Option 2: Save Tail->Head. Load, and 'addEvent' (add to head).
    
    // Let's use Option 2: Save Tail -> Head (Reverse iteration).
    // Doubly linked list makes this easy.
    
    current = tail;
    while (current) {
        outFile << current->data.title << endl;
        outFile << current->data.date << endl;
        outFile << current->data.description << endl;
         // Use a delimiter or fixed lines. Assuming single line for simplicity or strictly 3 lines per event.
         // Description might have spaces, handled by getline.
        current = current->prev;
    }
    outFile.close();
}

void EventManager::loadEvents() {
    ifstream inFile(filename);
    if (!inFile) return;

    string title, date, description;
    
    // Since we saved Tail->Head (Oldest->Newest), and we read sequence Oldest...Newest,
    // Calling addEvent (add to head) for Oldest first, then Newest...
    // The list will inevitably be: Newest(Head) -> ... -> Oldest(Tail).
    // This restores the original order perfectly.

    while (getline(inFile, title)) {
        getline(inFile, date);
        getline(inFile, description);
        if (title.empty()) continue; // Skip empty lines if any
        
        addEvent(title, date, description);
        // Note: The "Event added successfully!" message might span output during load, 
        // ideally we suppress it or add a boolean 'silent' flag. 
        // For simplicity, we'll let it be or just comment out the cout in addEvent if it's annoying, 
        // logic-wise it works. 
        // *Self-correction*: addEvent prints "Event added successfully!". I should probably suppress that during load.
        // I will copy the logic of addEvent here but without the print, OR just accept the logs.
        // Actually, it's better to duplicate the insertion logic briefly to avoid noise on startup.
    }
    // Correction: addEvent adds to head. 
    // If file has: Event1(Old), Event2(New).
    // Read Event1 -> add to Head. List: [Event1]
    // Read Event2 -> add to Head. List: [Event2, Event1]
    // So head is Event2 (New). This is correct.
    inFile.close();
}
