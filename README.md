# GIKI Raabta – Smart Campus Management System

**A Data Structures & Algorithms Semester Project**

## Project Overview
GIKI Raabta is a terminal-based application designed to streamline residential life at the Ghulam Ishaq Khan Institute (GIKI). Given the fully residential nature of the campus, this system aims to bridge the gap between students and administration by digitizing two core aspects of campus life: complaint management and social connectivity.

Unlike standard complaint portals that treat every issue equally, GIKI Raabta uses an algorithmic approach to prioritize maintenance tasks based on severity. It also features a centralized event feed to replace scattered notices.

## Technical Implementation
* **Language:** C++ (Standard 17)
* **Architecture:** Modular OOP design (Classes for Users, Complaints, Events)
* **Data Persistence:** File Handling (.txt database)
* **Interface:** Command Line Interface (CLI)

## Key Features & Data Structures
This project demonstrates the practical application of data structures to solve real-world efficiency problems.

### 1. Smart Complaint Prioritization
Instead of a simple First-Come-First-Serve list, the system decides which complaint requires immediate attention.
* **Data Structure:** Max-Heap (Priority Queue)
* **Logic:** A custom algorithm assigns a "weight" to every complaint. For example, a gas leak (severity 100) will automatically jump ahead of a broken chair (severity 10), even if the chair was reported first. This ensures critical infrastructure is maintained efficiently.

### 2. Campus Event Feed
A scrolling feed where students can view upcoming society events, workshops, and announcements.
* **Data Structure:** Doubly Linked List
* **Logic:** Allows users to traverse the event history forward and backward efficiently without reloading data.

### 3. User Authentication
A secure login system distinguishing between 'Student' and 'Admin' roles.
* **Data Structure:** Hash Map (std::unordered_map)
* **Logic:** Provides O(1) time complexity for login lookups, ensuring instant access even as the user base grows.


## Installation and Usage
Since this project does not include pre-compiled binaries, you will need to build it from the source code.

1.  **Clone the Repository**
    ```bash
    git clone [https://github.com/YOUR_USERNAME/GIKI_Raabta.git](https://github.com/YOUR_USERNAME/GIKI_Raabta.git)
    cd GIKI_Raabta
    ```

2.  **Compile the Application**
    You can use g++ or any standard C++ compiler. Run the following command in your terminal:
    ```bash
    g++ *.cpp -o giki_raabta
    ```

3.  **Run the Executable**
    * **Windows:** `.\giki_raabta.exe`
    * **Mac/Linux:** `./giki_raabta`

## Default Login Credentials
The system uses `users.txt` to store credentials. You can use the following default admin account for testing:

* **Username:** `admin`
* **Password:** `admin123`

Students can register a new account directly through the main menu.

## File Structure
* `main.cpp` - The entry point of the application.
* `ComplaintSystem.cpp` - Contains the Max-Heap logic for maintenance.
* `EventManager.cpp` - Manages the linked list for the event feed.
* `UserManager.cpp` - Handles authentication and file I/O for users.
* `data/` - Directory containing text files for data persistence.

## Team
* [Your Name]
* [Teammate Name]
* [Teammate Name]
