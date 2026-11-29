#ifndef REQUESTQUEUE_H
#define REQUESTQUEUE_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ---------------- MODULE 1: QUEUE (using a SINGLY LINKED LIST) ----------------
// Student service requests are handled First-In-First-Out.
// enqueue at rear, dequeue from front -> both O(1).

struct Request
{
    int requestNo;
    int studentId;
    string type;
    string details;
};

struct QueueNode
{
    Request data;
    QueueNode* next;
};

class RequestQueue
{
private:
    QueueNode* front;
    QueueNode* rear;
    int count;
    int nextRequestNo;

public:
    RequestQueue()
    {
        front = NULL;
        rear = NULL;
        count = 0;
        nextRequestNo = 1;
    }

    ~RequestQueue()
    {
        while (!isEmpty())
            dequeue();
    }

    bool isEmpty()
    {
        return front == NULL;
    }

    int size()
    {
        return count;
    }

    int enqueue(int studentId, string type, string details)
    {
        QueueNode* node = new QueueNode;
        node->data.requestNo = nextRequestNo;
        node->data.studentId = studentId;
        node->data.type = type;
        node->data.details = details;
        node->next = NULL;

        if (rear == NULL)          // queue was empty
        {
            front = node;
            rear = node;
        }
        else
        {
            rear->next = node;
            rear = node;
        }
        count++;
        nextRequestNo++;
        return node->data.requestNo;
    }

    // removes the front request; returns false if queue is empty
    bool dequeue(Request &out)
    {
        if (isEmpty())
            return false;
        QueueNode* temp = front;
        out = temp->data;
        front = front->next;
        if (front == NULL)         // queue became empty
            rear = NULL;
        delete temp;
        count--;
        return true;
    }

    bool dequeue()
    {
        Request r;
        return dequeue(r);
    }

    bool peek(Request &out)
    {
        if (isEmpty())
            return false;
        out = front->data;
        return true;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "  No pending requests." << endl;
            return;
        }
        cout << left << setw(6) << "Pos" << setw(8) << "Req#" << setw(10) << "StudentID"
             << setw(16) << "Type" << "Details" << endl;
        cout << "-----------------------------------------------------------" << endl;
        QueueNode* temp = front;
        int pos = 1;
        while (temp != NULL)
        {
            cout << left << setw(6) << pos << setw(8) << temp->data.requestNo
                 << setw(10) << temp->data.studentId << setw(16) << temp->data.type
                 << temp->data.details << endl;
            temp = temp->next;
            pos++;
        }
        cout << "\n  Pending: " << count << "   (FRONT = Pos 1, REAR = Pos " << count << ")" << endl;
    }
};

#endif
