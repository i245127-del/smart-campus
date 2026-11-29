#ifndef PRIORITYHEAP_H
#define PRIORITYHEAP_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ---------------- MODULE 2: MIN-HEAP PRIORITY QUEUE ----------------
// Urgent requests (medical, security, etc.) jump ahead of normal ones.
// Priority 1 = most urgent. Smallest priority is always at index 0.
// Stored in an array: parent = (i-1)/2, left = 2i+1, right = 2i+2.
// insert / extractMin are O(log n).

struct UrgentRequest
{
    int priority;   // 1 (critical) ... 5 (low)
    int order;      // arrival order, breaks ties so equal priorities stay FIFO
    int studentId;
    string issue;
};

const int MAX_HEAP = 100;

class PriorityHeap
{
private:
    UrgentRequest heap[MAX_HEAP];
    int size;
    int arrivalCounter;

    // true if a should come out before b
    bool comesFirst(UrgentRequest a, UrgentRequest b)
    {
        if (a.priority != b.priority)
            return a.priority < b.priority;
        return a.order < b.order;
    }

    void swapItems(int i, int j)
    {
        UrgentRequest temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }

    void heapifyUp(int i)
    {
        while (i > 0)
        {
            int parent = (i - 1) / 2;
            if (comesFirst(heap[i], heap[parent]))
            {
                swapItems(i, parent);
                i = parent;
            }
            else
                break;
        }
    }

    // recursive heapify down
    void heapifyDown(int i)
    {
        int smallest = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        if (left < size && comesFirst(heap[left], heap[smallest]))
            smallest = left;
        if (right < size && comesFirst(heap[right], heap[smallest]))
            smallest = right;
        if (smallest != i)
        {
            swapItems(i, smallest);
            heapifyDown(smallest);
        }
    }

public:
    PriorityHeap()
    {
        size = 0;
        arrivalCounter = 0;
    }

    bool isEmpty()
    {
        return size == 0;
    }

    bool insert(int priority, int studentId, string issue)
    {
        if (size == MAX_HEAP)
            return false;
        heap[size].priority = priority;
        heap[size].order = ++arrivalCounter;
        heap[size].studentId = studentId;
        heap[size].issue = issue;
        heapifyUp(size);
        size++;
        return true;
    }

    bool extractMin(UrgentRequest &out)
    {
        if (isEmpty())
            return false;
        out = heap[0];
        heap[0] = heap[size - 1];
        size--;
        heapifyDown(0);
        return true;
    }

    // shows the raw heap array (useful for tracing in the viva)
    void display()
    {
        if (isEmpty())
        {
            cout << "  No urgent requests." << endl;
            return;
        }
        cout << left << setw(7) << "Index" << setw(10) << "Priority"
             << setw(11) << "StudentID" << "Issue" << endl;
        cout << "-----------------------------------------------" << endl;
        for (int i = 0; i < size; i++)
            cout << left << setw(7) << i << setw(10) << heap[i].priority
                 << setw(11) << heap[i].studentId << heap[i].issue << endl;
        cout << "\n  Index 0 is always the most urgent request." << endl;
    }
};

#endif
