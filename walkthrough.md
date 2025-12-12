# Walkthrough - GIKI Raabta (Final)

## Overview
GIKI Raabta is a comprehensive C++ console application for university management. It features:
- **User Authentication**: Student and Admin roles with O(1) lookup.
- **Complaint Management**: Priority-based system (Max-Heap) for Emergency/Electricity/WiFi issues.
- **Event Management**: Scrolling event feed (Doubly Linked List).
- **Persistence**: All data saved to `.txt` files.

## Verification Log

### Final Build
- Command: `g++ main.cpp User.cpp UserManager.cpp ComplaintSystem.cpp EventManager.cpp -o giki_raabta`
- Status: **Success**

### Feature Checklist
1.  **User Roles**:
    - [x] Login/Register
    - [x] Admin Menu (Resolve Complaints, Post Events)
    - [x] Student Menu (Lodge Complaint, View Events)
2.  **Complaint System**:
    - [x] Priority Calculation (Emergency=100)
    - [x] Resolution Order (Heap Property)
    - [x] Persistence (`complaints.txt`)
3.  **Event System**:
    - [x] Add Event (Admin)
    - [x] View Loop (Next/Prev)
    - [x] Persistence (`events.txt`)
4.  **UI**:
    - [x] ASCII Art Logo
    - [x] Cohesive Navigation

## How to Run
1. Compile: `g++ *.cpp -o giki_raabta`
2. Run: `./giki_raabta`
