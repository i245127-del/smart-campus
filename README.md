# Smart Campus Management System

**CS2003 – Data Structures & Business Applications | Capstone Project**

A console-based C++ application that manages the day-to-day operations of a university campus: student records, student service requests, campus navigation and record processing. Each feature is built on a data structure or algorithm studied this semester.

---

## 1. Business Scenario

A university needs one system that can:

- Handle student service requests (transcripts, fee challans, ID cards) **fairly, in arrival order**, while letting **emergencies jump the line**
- Store thousands of student records and **find any student quickly by ID**
- Help students and visitors find the **shortest walking route** between buildings
- Plan the **cheapest way to connect every building** to the campus network
- **Sort and search** student records and compare algorithm efficiency

---

## 2. System Architecture

```
                     main.cpp  (menus + glue code)
                          |
   -------------------------------------------------------------
   |               |                 |                         |
 Module 1        Module 2          Module 3                Module 4
 Linear          Hierarchical      Graphs                  Data Processing
 -------         ------------      ------                  ---------------
 Students.h      BST.h             CampusGraph.h           SortSearch.h
 (Dynamic Array) (Binary Search    (Adjacency Matrix,      (Merge Sort, Bubble Sort,
 RequestQueue.h   Tree)             BFS, Dijkstra,          Binary Search (iterative
 (Linked Queue)  PriorityHeap.h     Prim's MST)             + recursive), Linear Search,
 ActionStack.h   (Min-Heap)                                 Benchmark)
 (Linked Stack)
                          |
                       Utils.h  (safe input, headings)
```

**Data flow:** every student is stored in **two** structures at the same time:

| Structure | Why |
|---|---|
| Dynamic array (`StudentList`) | Keeps registration order; easy to copy for sorting/searching |
| BST (`studentTree`) | O(log n) average search by ID, inorder traversal gives a sorted list for free |

Register, remove, update and undo always update **both** so they stay consistent.

---

## 3. Feature Breakdown

### Module 1 – Linear Structures (`Students.h`, `RequestQueue.h`, `ActionStack.h`)

| Topic | Where | Use in the system | Complexity |
|---|---|---|---|
| **Dynamic Array** | `StudentList` | Holds all student records; capacity doubles when full | add: O(1) amortised |
| **Singly Linked List Queue** | `RequestQueue` | Service requests served FIFO (first come, first served) | enqueue/dequeue: O(1) |
| **Stack (linked)** | `ActionStack` | Records every add/remove so the last one can be **undone** (LIFO) | push/pop: O(1) |

### Module 2 – Hierarchical Structures (`BST.h`, `PriorityHeap.h`)

| Topic | Where | Use in the system | Complexity |
|---|---|---|---|
| **Binary Search Tree** | `BST` | Students keyed by ID: insert, search (shows comparisons), delete (all 3 cases), inorder display, sideways tree print, height | O(h), avg O(log n) |
| **Min-Heap Priority Queue** | `PriorityHeap` | Urgent requests (priority 1 = critical) are always handled first; ties stay FIFO | insert/extract: O(log n) |

### Module 3 – Graph Algorithms (`CampusGraph.h`)

| Topic | Use in the system | Complexity |
|---|---|---|
| **Adjacency Matrix** | Buildings = nodes, paths = weighted edges (metres) | — |
| **BFS** | "Explore nearby buildings" – lists buildings by how many paths away they are | O(V²) |
| **Dijkstra's Algorithm** | Shortest walking route + total distance + walking time | O(V²) |
| **Prim's MST** | Minimum total cable needed to connect every building to the network | O(V²) |

### Module 4 – Data Processing (`SortSearch.h`)

| Topic | Use in the system | Complexity |
|---|---|---|
| **Merge Sort (recursive)** | Sort students by ID | O(n log n) |
| **Bubble Sort** | Sort students by name | O(n²) |
| **Binary Search** (iterative, prints every step + recursive version) | Find student by ID on the sorted array | O(log n) |
| **Linear Search** | Find student by full name (unsorted data) | O(n) |
| **Benchmarking** | Times Bubble vs Merge sort on 1,000 / 5,000 / 10,000 random records using `clock()` | — |
| **Recursion** | Merge sort, recursive binary search, all BST operations, heapify-down, path printing in Dijkstra | — |

---

## 4. Design Decisions (inclusion / exclusion)

- **Why an adjacency matrix and not a list?** A campus has few buildings (≤ 20) and many of them are connected, so the matrix is small, simple, and gives O(1) edge lookup. A list would save memory only for large sparse graphs.
- **Why a BST and not an AVL tree?** Student IDs are registered in mixed order, so the tree stays reasonably balanced in practice. An AVL tree would guarantee O(log n) even for sorted inserts; this is the natural next upgrade if IDs were entered in sequence.
- **Why a linked-list queue?** The number of requests isn't known in advance, so a linked list never overflows and never wastes space.
- **Why a heap for urgent requests?** A sorted list would make insert O(n); the heap does both insert and remove in O(log n).
- **Why keep both an array and a BST?** The BST is best for lookups; the array is best for sorting, binary search and keeping registration order.
- **Excluded: Bellman-Ford** – walking distances are never negative, so Dijkstra is correct and faster.
- **Excluded: Kruskal's** – Prim's suits a dense adjacency matrix better; Kruskal needs an edge list + union-find.
- **Excluded: DFS** – BFS answers the "how many hops away" question directly; DFS doesn't give levels.

---

## 5. How to Compile and Run

```bash
g++ main.cpp -o campus
./campus          # Windows: campus.exe
```

Works with any standard C++ compiler (g++, Dev-C++, Code::Blocks, Visual Studio). Only standard libraries are used. Sample students, requests and an 8-building campus map load automatically so the demo is ready immediately.

---

## 6. Project Structure

```
SmartCampus/
├── main.cpp           Menus and system integration
├── Utils.h            Safe input + display helpers
├── Students.h         Student struct + dynamic array
├── RequestQueue.h     Linked-list queue
├── ActionStack.h      Linked-list stack (undo)
├── BST.h              Binary search tree
├── PriorityHeap.h     Min-heap priority queue
├── CampusGraph.h      Graph, BFS, Dijkstra, Prim's
├── SortSearch.h       Sorting, searching, benchmark
└── README.md
```

---

## 7. Group Members

| Name | Roll No. | Modules |
|---|---|---|
| Asiya Usman | 24i-5127 | 
| Amna Kanwal | 24i-5154 | 
| Ayesha Asif | 24i-5108 | 

