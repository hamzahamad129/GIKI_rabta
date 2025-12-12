#include "ComplaintSystem.h"
#include <iostream>
#include <fstream>
#include <algorithm> // for swap

using namespace std;

ComplaintSystem::ComplaintSystem() {
    loadComplaints();
}

ComplaintSystem::~ComplaintSystem() {
    saveComplaints();
}

int ComplaintSystem::calculatePriority(string type) {
    if (type == "Emergency") return 100;
    if (type == "Electricity") return 70;
    if (type == "WiFi") return 30;
    return 10; // Default low priority
}

void ComplaintSystem::siftUp(int index) {
    if (index == 0) return;
    int parentIndex = (index - 1) / 2;
    if (heap[index].priorityScore > heap[parentIndex].priorityScore) {
        swap(heap[index], heap[parentIndex]);
        siftUp(parentIndex);
    }
}

void ComplaintSystem::siftDown(int index) {
    int leftChild = 2 * index + 1;
    int rightChild = 2 * index + 2;
    int largest = index;

    if (leftChild < heap.size() && heap[leftChild].priorityScore > heap[largest].priorityScore) {
        largest = leftChild;
    }

    if (rightChild < heap.size() && heap[rightChild].priorityScore > heap[largest].priorityScore) {
        largest = rightChild;
    }

    if (largest != index) {
        swap(heap[index], heap[largest]);
        siftDown(largest);
    }
}

void ComplaintSystem::lodgeComplaint(string studentName, string description, string type) {
    int priority = calculatePriority(type);
    Complaint newComplaint(extractIdCounter++, studentName, description, type, priority);
    heap.push_back(newComplaint);
    siftUp(heap.size() - 1);
    cout << "Complaint Lodged Successfully! Priority Score: " << priority << endl;
}

void ComplaintSystem::resolveNext() {
    if (heap.empty()) {
        cout << "No complaints to resolve." << endl;
        return;
    }

    Complaint resolved = heap[0];
    cout << "Resolving Complaint ID: " << resolved.id << endl;
    cout << "Student: " << resolved.studentName << endl;
    cout << "Type: " << resolved.type << " (Priority: " << resolved.priorityScore << ")" << endl;
    cout << "Description: " << resolved.description << endl;

    // Move last element to root and sift down
    heap[0] = heap.back();
    heap.pop_back();
    siftDown(0);
}

void ComplaintSystem::loadComplaints() {
    ifstream inFile(filename);
    if (!inFile) return;

    int id, priority;
    string name, type, desc;
    // Simple parsing assumption: description does not contain newlines for this simple format
    // A more robust format might be needed if description contains spaces, but for now we'll assume single word or handle carefully.
    // Actually, let's use a simpler format allowing spaces if we use specific delimiters, but user request implies simple console.
    // For safety with strings containing spaces, we might need a delimiter, but standard >> stops at space. 
    // Let's assume description is a single word or use getline. 
    // Implementation Plan didn't specify format details. I'll use simple space/newline separation for now.
    // Better: use getline for description? But mixing >> and getline is tricky.
    // I'll stick to space-delimited for simplicity unless critical.
    
    // Changing approach slightly for file I/O to be robust:
    // Format: ID Priority Name Type Description(rest of line)
    
    while (inFile >> id >> priority >> name >> type) {
        getline(inFile, desc); // Read rest of line as description
        if (!desc.empty() && desc[0] == ' ') desc.erase(0, 1); // Remove leading space
        
        Complaint c(id, name, desc, type, priority);
        heap.push_back(c);
        if (id >= extractIdCounter) extractIdCounter = id + 1;
    }
    // No need to heapify if loaded in order, but safely we should probably rebuild heap or assume saved in somewhat order?
    // Actually if we append and siftUp, it's safe. But since we just push_back, let's heapify.
    // Or just re-insert. But push_back is fast.
    // Since we save the heap as is (array order), loading it back into a vector keeps the heap property!
    inFile.close();
}

void ComplaintSystem::saveComplaints() {
    ofstream outFile(filename);
    if (!outFile) {
        cerr << "Error saving complaints!" << endl;
        return;
    }

    for (const auto& c : heap) {
        outFile << c.id << " " << c.priorityScore << " " << c.studentName << " " << c.type << " " << c.description << endl;
    }
    outFile.close();
}

bool ComplaintSystem::isEmpty() const {
    return heap.empty();
}

void ComplaintSystem::printAllComplaints() const {
    if (heap.empty()) {
        cout << "No pending complaints." << endl;
        return;
    }
    cout << "\n--- Pending Complaints (Heap View) ---\n";
    for (const auto& c : heap) {
        cout << "ID: " << c.id << " [" << c.type << ": " << c.priorityScore << "] - " << c.studentName << endl;
    }
}
