#ifndef STUDENTS_H
#define STUDENTS_H

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ---------------- MODULE 1 (part): DYNAMIC ARRAY ----------------
// Stores all student records. Grows (doubles) automatically when full.

struct Student
{
    int id;
    string name;
    string dept;
    float cgpa;
};

void printStudentHeader()
{
    cout << left << setw(8) << "ID" << setw(22) << "Name"
         << setw(10) << "Dept" << "CGPA" << endl;
    cout << "--------------------------------------------------" << endl;
}

void printStudent(Student s)
{
    cout << left << setw(8) << s.id << setw(22) << s.name
         << setw(10) << s.dept << fixed << setprecision(2) << s.cgpa << endl;
}

class StudentList
{
private:
    Student* arr;
    int size;
    int capacity;

    void grow()
    {
        capacity = capacity * 2;
        Student* temp = new Student[capacity];
        for (int i = 0; i < size; i++)
            temp[i] = arr[i];
        delete[] arr;
        arr = temp;
        cout << "  [Dynamic array resized: new capacity = " << capacity << "]" << endl;
    }

public:
    StudentList()
    {
        capacity = 4;
        size = 0;
        arr = new Student[capacity];
    }

    ~StudentList()
    {
        delete[] arr;
    }

    void add(Student s)
    {
        if (size == capacity)
            grow();
        arr[size] = s;
        size++;
    }

    bool removeById(int id)
    {
        for (int i = 0; i < size; i++)
        {
            if (arr[i].id == id)
            {
                // shift everything after it one step left
                for (int j = i; j < size - 1; j++)
                    arr[j] = arr[j + 1];
                size--;
                return true;
            }
        }
        return false;
    }

    bool updateCgpa(int id, float cgpa)
    {
        for (int i = 0; i < size; i++)
        {
            if (arr[i].id == id)
            {
                arr[i].cgpa = cgpa;
                return true;
            }
        }
        return false;
    }

    int getSize()
    {
        return size;
    }

    int getCapacity()
    {
        return capacity;
    }

    // copies records into another array (used for sorting without
    // changing the original order)
    void copyTo(Student dest[])
    {
        for (int i = 0; i < size; i++)
            dest[i] = arr[i];
    }

    void display()
    {
        if (size == 0)
        {
            cout << "  No students registered." << endl;
            return;
        }
        printStudentHeader();
        for (int i = 0; i < size; i++)
            printStudent(arr[i]);
        cout << "\n  Total: " << size << " (array capacity " << capacity << ")" << endl;
    }
};

#endif
