# Implementation Plan - Events Module

## Goal Description
Add an Events Module where Admins can post events and Students can view them using a "Next/Previous" scrolling interface. The backend will use a Doubly Linked List (DLL).

## Proposed Changes

### Core Structures

#### [NEW] [Event.h](file:///d:/DSA_project/Event.h)
- Struct `Event`:
    - `string title`, `date`, `description`
    - `vector<string> comments`
- Struct `EventNode`:
    - `Event data`
    - `EventNode* next`
    - `EventNode* prev`

#### [NEW] [EventManager.h](file:///d:/DSA_project/EventManager.h)
- Class `EventManager`:
    - `EventNode* head`
    - `EventNode* tail`
    - `void addEvent(Event e)` (Adds to head)
    - `void viewEvents()` (Interactive loop)
    - `void loadEvents()`
    - `void saveEvents()`
    - `void addComment(int eventIndex, string comment)` (Optional, but user mentioned comments)

#### [NEW] [EventManager.cpp](file:///d:/DSA_project/EventManager.cpp)
- **DLL Logic**:
    - `addEvent`: Standard DLL insertion at head.
    - `viewEvents`:
        - maintain `current` pointer.
        - `n`: `current = current->next`
        - `p`: `current = current->prev`
        - `q`: Quit.
- **File I/O**:
    - `events.txt`
    - Format: `Title` \n `Date` \n `Description` \n `CommentCount` \n `Comment1`...

### Integration

#### [Main Loop] [main.cpp](file:///d:/DSA_project/main.cpp)
- **Admin**: Add option "Add Event".
- **Student**: Add option "View Events".

## Verification Plan

### Manual Verification
1.  **Add Event (Admin)**:
    - Add "Welcome Party", "12 Dec", "Fun time".
    - Add "Exam", "15 Dec", "Study hard".
2.  **View Events (Student)**:
    - Should see "Exam" first (Stack style / Head).
    - Press 'n' -> See "Welcome Party".
    - Press 'p' -> Back to "Exam".
3.  **Persistence**:
    - Restart app, view events.
