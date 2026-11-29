// Asiya Usman, Amna Kanwal & Ayesha Asif
// =====================================================================
//  Module 1 - Linear     : Dynamic Array, Linked-List Queue, Stack
//  Module 2 - Hierarchical: Binary Search Tree, Min-Heap Priority Queue
//  Module 3 - Graphs     : Adjacency Matrix, BFS, Dijkstra, Prim's MST
//  Module 4 - Processing : Bubble/Merge Sort, Linear/Binary Search,
//                          Recursion, Sorting Benchmark

#include <iostream>
#include <string>
using namespace std;

#include "Utils.h"
#include "Students.h"
#include "BST.h"
#include "ActionStack.h"
#include "RequestQueue.h"
#include "PriorityHeap.h"
#include "CampusGraph.h"
#include "SortSearch.h"

// ---------------- Global system data ----------------
StudentList students;   // dynamic array: all records in insertion order
BST studentTree;        // BST: fast lookup by ID
ActionStack history;    // stack: undo last add/remove
RequestQueue requests;  // queue: normal service requests (FIFO)
PriorityHeap urgent;    // min-heap: urgent requests by priority
CampusGraph campus;     // graph: buildings and paths

// ---------------- Sample data so the demo starts ready ----------------
void addStudentToSystem(Student s)
{
    students.add(s);
    studentTree.insert(s);
}

void loadSampleData()
{
    Student list[8] = {
        {1050, "Ayesha Khan", "BBA", 3.45},
        {1020, "Bilal Ahmed", "CS", 3.10},
        {1080, "Sara Malik", "EE", 3.80},
        {1010, "Hamza Ali", "CS", 2.95},
        {1030, "Zainab Raza", "BBA", 3.60},
        {1070, "Usman Tariq", "AF", 3.25},
        {1090, "Fatima Noor", "CS", 3.92},
        {1060, "Omar Sheikh", "EE", 2.70}};
    for (int i = 0; i < 8; i++)
        addStudentToSystem(list[i]);

    requests.enqueue(1020, "Fee Challan", "Duplicate challan needed");
    requests.enqueue(1050, "Transcript", "Official transcript for internship");
    requests.enqueue(1090, "ID Card", "Lost student card");

    urgent.insert(3, 1070, "Lab equipment fault");
    urgent.insert(1, 1030, "Medical emergency in Block C");
    urgent.insert(2, 1010, "Locked out of hostel room");

    string b[8] = {"Main Gate", "Admin Block", "Library", "CS Block",
                   "Business Block", "Cafeteria", "Hostel", "Sports Complex"};
    for (int i = 0; i < 8; i++)
        campus.addBuilding(b[i]);

    campus.addPath(0, 1, 120);  // Main Gate - Admin
    campus.addPath(0, 5, 300);  // Main Gate - Cafeteria
    campus.addPath(1, 2, 150);  // Admin - Library
    campus.addPath(1, 4, 200);  // Admin - Business
    campus.addPath(2, 3, 100);  // Library - CS
    campus.addPath(2, 5, 180);  // Library - Cafeteria
    campus.addPath(3, 4, 250);  // CS - Business
    campus.addPath(3, 6, 400);  // CS - Hostel
    campus.addPath(5, 6, 220);  // Cafeteria - Hostel
    campus.addPath(6, 7, 160);  // Hostel - Sports
    campus.addPath(4, 7, 500);  // Business - Sports
}

// =====================================================================
//                    MODULE 1: SERVICE REQUESTS
// =====================================================================
void serviceRequestMenu()
{
    int choice;
    do
    {
        printTitle("MODULE 1: STUDENT SERVICE REQUESTS (Queue)");
        cout << "  1. Submit a normal request (enqueue)\n";
        cout << "  2. Process next normal request (dequeue)\n";
        cout << "  3. View next request (peek)\n";
        cout << "  4. View all pending requests\n";
        cout << "  5. Submit an URGENT request (priority queue)\n";
        cout << "  6. Process most urgent request\n";
        cout << "  7. View urgent heap array\n";
        cout << "  0. Back\n";
        choice = readInt("\n  Enter choice: ");

        if (choice == 1)
        {
            int id = readInt("  Student ID: ");
            if (!studentTree.exists(id))
            {
                cout << "  No student with this ID is registered." << endl;
            }
            else
            {
                cout << "  Request type: 1.Transcript  2.Fee Challan  3.ID Card  4.Other\n";
                int t = readInt("  Choose: ");
                string type;
                if (t == 1) type = "Transcript";
                else if (t == 2) type = "Fee Challan";
                else if (t == 3) type = "ID Card";
                else type = "Other";
                string details = readLine("  Details: ");
                int no = requests.enqueue(id, type, details);
                cout << "  Request #" << no << " added. Position in line: " << requests.size() << endl;
            }
        }
        else if (choice == 2)
        {
            Request r;
            if (requests.dequeue(r))
                cout << "  Processed Request #" << r.requestNo << " for student " << r.studentId
                     << " [" << r.type << "] - " << r.details << endl;
            else
                cout << "  Queue is empty (underflow)." << endl;
        }
        else if (choice == 3)
        {
            Request r;
            if (requests.peek(r))
                cout << "  Next: Request #" << r.requestNo << " by " << r.studentId
                     << " [" << r.type << "]" << endl;
            else
                cout << "  Queue is empty." << endl;
        }
        else if (choice == 4)
        {
            requests.display();
        }
        else if (choice == 5)
        {
            int id = readInt("  Student ID: ");
            if (!studentTree.exists(id))
            {
                cout << "  No student with this ID is registered." << endl;
            }
            else
            {
                int p = readInt("  Priority (1 = critical ... 5 = low): ");
                while (p < 1 || p > 5)
                    p = readInt("  Enter 1 to 5: ");
                string issue = readLine("  Issue: ");
                if (urgent.insert(p, id, issue))
                    cout << "  Urgent request added." << endl;
                else
                    cout << "  Heap is full." << endl;
            }
        }
        else if (choice == 6)
        {
            UrgentRequest u;
            if (urgent.extractMin(u))
                cout << "  Handling [Priority " << u.priority << "] student " << u.studentId
                     << ": " << u.issue << endl;
            else
                cout << "  No urgent requests." << endl;
        }
        else if (choice == 7)
        {
            urgent.display();
        }

        if (choice != 0)
            pauseScreen();
    } while (choice != 0);
}

// =====================================================================
//                    MODULE 2: STUDENT RECORDS
// =====================================================================
void studentRecordsMenu()
{
    int choice;
    do
    {
        printTitle("MODULE 2: STUDENT RECORDS (BST)");
        cout << "  1. Register new student\n";
        cout << "  2. Search student by ID (BST)\n";
        cout << "  3. Update student CGPA\n";
        cout << "  4. Remove student\n";
        cout << "  5. Display all (BST inorder = sorted by ID)\n";
        cout << "  6. Display all (dynamic array = registration order)\n";
        cout << "  7. Show BST structure\n";
        cout << "  8. Undo last add/remove (stack)\n";
        cout << "  9. View action history\n";
        cout << "  0. Back\n";
        choice = readInt("\n  Enter choice: ");

        if (choice == 1)
        {
            Student s;
            s.id = readInt("  Student ID: ");
            if (s.id <= 0)
                cout << "  ID must be positive." << endl;
            else if (studentTree.exists(s.id))
                cout << "  A student with this ID already exists." << endl;
            else
            {
                s.name = readLine("  Name: ");
                s.dept = readLine("  Department: ");
                s.cgpa = readFloat("  CGPA: ");
                while (s.cgpa < 0 || s.cgpa > 4)
                    s.cgpa = readFloat("  CGPA must be 0.00 - 4.00: ");
                addStudentToSystem(s);
                history.push("ADD", s);
                cout << "  Student registered." << endl;
            }
        }
        else if (choice == 2)
        {
            int id = readInt("  Enter ID to search: ");
            int comparisons;
            Student* s = studentTree.search(id, comparisons);
            if (s != NULL)
            {
                cout << "\n  Found after " << comparisons << " comparison(s):\n\n";
                printStudentHeader();
                printStudent(*s);
            }
            else
                cout << "  Not found (" << comparisons << " comparisons)." << endl;
        }
        else if (choice == 3)
        {
            int id = readInt("  Enter ID: ");
            int c;
            Student* s = studentTree.search(id, c);
            if (s == NULL)
                cout << "  Not found." << endl;
            else
            {
                float g = readFloat("  New CGPA: ");
                while (g < 0 || g > 4)
                    g = readFloat("  CGPA must be 0.00 - 4.00: ");
                // keep both structures consistent
                s->cgpa = g;
                students.updateCgpa(id, g);
                cout << "  CGPA updated." << endl;
            }
        }
        else if (choice == 4)
        {
            int id = readInt("  Enter ID to remove: ");
            int c;
            Student* s = studentTree.search(id, c);
            if (s == NULL)
                cout << "  Not found." << endl;
            else
            {
                Student copy = *s;  // save before deleting
                studentTree.remove(id);
                students.removeById(id);
                history.push("REMOVE", copy);
                cout << "  Student " << copy.name << " removed." << endl;
            }
        }
        else if (choice == 5)
        {
            studentTree.displayInorder();
        }
        else if (choice == 6)
        {
            students.display();
        }
        else if (choice == 7)
        {
            studentTree.displayStructure();
        }
        else if (choice == 8)
        {
            Action a;
            if (!history.pop(a))
                cout << "  Nothing to undo." << endl;
            else if (a.type == "ADD")
            {
                studentTree.remove(a.student.id);
                students.removeById(a.student.id);
                cout << "  Undone: registration of " << a.student.name << " removed." << endl;
            }
            else
            {
                addStudentToSystem(a.student);
                cout << "  Undone: " << a.student.name << " restored." << endl;
            }
        }
        else if (choice == 9)
        {
            history.display();
        }

        if (choice != 0)
            pauseScreen();
    } while (choice != 0);
}

// =====================================================================
//                    MODULE 3: CAMPUS NAVIGATION
// =====================================================================
int chooseBuilding(string prompt)
{
    campus.listBuildings();
    int b = readInt(prompt);
    while (b < 0 || b >= campus.getCount())
        b = readInt("  Invalid building. " + prompt);
    return b;
}

void navigationMenu()
{
    int choice;
    do
    {
        printTitle("MODULE 3: CAMPUS NAVIGATION (Graph)");
        cout << "  1. View campus map (buildings and paths)\n";
        cout << "  2. Find shortest route (Dijkstra)\n";
        cout << "  3. Explore nearby buildings (BFS)\n";
        cout << "  4. Plan network cabling (Prim's MST)\n";
        cout << "  5. Add a new building\n";
        cout << "  6. Add a new path\n";
        cout << "  0. Back\n";
        choice = readInt("\n  Enter choice: ");

        if (choice == 1)
        {
            campus.displayMap();
        }
        else if (choice == 2)
        {
            int s = chooseBuilding("  From (number): ");
            int d = chooseBuilding("  To (number): ");
            campus.shortestRoute(s, d);
        }
        else if (choice == 3)
        {
            int s = chooseBuilding("  Start from (number): ");
            campus.bfs(s);
        }
        else if (choice == 4)
        {
            campus.primMST();
        }
        else if (choice == 5)
        {
            string name = readLine("  Building name: ");
            if (campus.addBuilding(name))
                cout << "  Building added. Remember to connect it with a path." << endl;
            else
                cout << "  Maximum buildings reached." << endl;
        }
        else if (choice == 6)
        {
            int u = chooseBuilding("  First building: ");
            int v = chooseBuilding("  Second building: ");
            int d = readInt("  Distance (m): ");
            if (campus.addPath(u, v, d))
                cout << "  Path added." << endl;
            else
                cout << "  Invalid path." << endl;
        }

        if (choice != 0)
            pauseScreen();
    } while (choice != 0);
}

// =====================================================================
//                    MODULE 4: DATA PROCESSING
// =====================================================================
void dataProcessingMenu()
{
    int choice;
    do
    {
        printTitle("MODULE 4: SEARCHING & SORTING");
        cout << "  1. Sort students by ID (Merge Sort)\n";
        cout << "  2. Sort students by Name (Bubble Sort)\n";
        cout << "  3. Binary search by ID (shows each step)\n";
        cout << "  4. Linear search by Name\n";
        cout << "  5. Benchmark: Bubble Sort vs Merge Sort\n";
        cout << "  0. Back\n";
        choice = readInt("\n  Enter choice: ");

        int n = students.getSize();
        if (choice >= 1 && choice <= 4 && n == 0)
        {
            cout << "  No students to process." << endl;
            pauseScreen();
            continue;
        }

        // work on a copy so the original registration order is kept
        Student* arr = NULL;
        if (choice >= 1 && choice <= 4)
        {
            arr = new Student[n];
            students.copyTo(arr);
        }

        if (choice == 1)
        {
            mergeSortById(arr, 0, n - 1);
            cout << "\n  Sorted by ID (Merge Sort):\n\n";
            printStudentHeader();
            for (int i = 0; i < n; i++)
                printStudent(arr[i]);
        }
        else if (choice == 2)
        {
            bubbleSortByName(arr, n);
            cout << "\n  Sorted by Name (Bubble Sort):\n\n";
            printStudentHeader();
            for (int i = 0; i < n; i++)
                printStudent(arr[i]);
        }
        else if (choice == 3)
        {
            mergeSortById(arr, 0, n - 1);   // binary search needs sorted data
            int id = readInt("  Enter ID: ");
            int steps;
            cout << endl;
            int idx = binarySearchById(arr, n, id, steps);
            if (idx != -1)
            {
                cout << "\n  Found at index " << idx << " in " << steps << " step(s):\n\n";
                printStudentHeader();
                printStudent(arr[idx]);
            }
            else
                cout << "\n  Not found after " << steps << " step(s)." << endl;

            int r = binarySearchRecursive(arr, 0, n - 1, id);
            cout << "  (Recursive version result index: " << r << ")" << endl;
        }
        else if (choice == 4)
        {
            string name = readLine("  Enter full name: ");
            int idx = linearSearchByName(arr, n, name);
            if (idx != -1)
            {
                printStudentHeader();
                printStudent(arr[idx]);
            }
            else
                cout << "  Not found." << endl;
        }
        else if (choice == 5)
        {
            cout << "  Running... (10,000 records may take a few seconds)" << endl;
            runBenchmark();
        }

        if (arr != NULL)
            delete[] arr;

        if (choice != 0)
            pauseScreen();
    } while (choice != 0);
}

// =====================================================================
//                              MAIN
// =====================================================================
void showDashboard()
{
    printTitle("SMART CAMPUS MANAGEMENT SYSTEM");
    cout << "  Students registered : " << students.getSize() << endl;
    cout << "  Pending requests    : " << requests.size() << endl;
    cout << "  Campus buildings    : " << campus.getCount() << endl;
    cout << "--------------------------------------------------\n";
    cout << "  1. Student Service Requests   (Queue / Heap)\n";
    cout << "  2. Student Records            (BST / Stack)\n";
    cout << "  3. Campus Navigation          (Graph / Dijkstra)\n";
    cout << "  4. Searching & Sorting        (Sort / Search)\n";
    cout << "  0. Exit\n";
}

int main()
{
    loadSampleData();

    int choice;
    do
    {
        showDashboard();
        choice = readInt("\n  Enter choice: ");

        if (choice == 1)
            serviceRequestMenu();
        else if (choice == 2)
            studentRecordsMenu();
        else if (choice == 3)
            navigationMenu();
        else if (choice == 4)
            dataProcessingMenu();
        else if (choice != 0)
            cout << "  Invalid choice." << endl;
    } while (choice != 0);

    cout << "\n  Goodbye!\n";
    return 0;
}
