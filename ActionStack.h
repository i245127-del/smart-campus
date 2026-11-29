#ifndef ACTIONSTACK_H
#define ACTIONSTACK_H

#include <iostream>
#include <string>
#include "Students.h"
using namespace std;

// ---------------- MODULE 1: STACK (linked list based) ----------------
// Keeps a history of student add/remove actions so the LAST action
// can be undone (Last-In-First-Out). push / pop are O(1).

struct Action
{
    string type;      // "ADD" or "REMOVE"
    Student student;  // the student that was added / removed
};

struct StackNode
{
    Action data;
    StackNode* next;
};

class ActionStack
{
private:
    StackNode* top;
    int count;

public:
    ActionStack()
    {
        top = NULL;
        count = 0;
    }

    ~ActionStack()
    {
        Action a;
        while (pop(a)) {}
    }

    bool isEmpty()
    {
        return top == NULL;
    }

    void push(string type, Student s)
    {
        StackNode* node = new StackNode;
        node->data.type = type;
        node->data.student = s;
        node->next = top;
        top = node;
        count++;
    }

    bool pop(Action &out)
    {
        if (isEmpty())
            return false;
        StackNode* temp = top;
        out = temp->data;
        top = top->next;
        delete temp;
        count--;
        return true;
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "  No actions recorded." << endl;
            return;
        }
        cout << "  (TOP = most recent)" << endl;
        StackNode* temp = top;
        while (temp != NULL)
        {
            cout << "   " << temp->data.type << " -> " << temp->data.student.id
                 << " (" << temp->data.student.name << ")" << endl;
            temp = temp->next;
        }
    }
};

#endif
