#ifndef SORTSEARCH_H
#define SORTSEARCH_H

#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>
#include "Students.h"
using namespace std;

// ---------------- MODULE 4: SORTING, SEARCHING, BENCHMARKING ----------------

// ---- Bubble sort by NAME, O(n^2) - simple, fine for small lists ----
void bubbleSortByName(Student a[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (a[j].name > a[j + 1].name)
            {
                Student temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped)       // already sorted -> stop early
            break;
    }
}

// ---- Bubble sort by ID (only used for the benchmark comparison) ----
void bubbleSortById(Student a[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (a[j].id > a[j + 1].id)
            {
                Student temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped)
            break;
    }
}

// ---- Merge sort by ID, O(n log n), RECURSIVE ----
void merge(Student a[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;
    Student* L = new Student[n1];
    Student* R = new Student[n2];

    for (int i = 0; i < n1; i++)
        L[i] = a[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = a[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
    {
        if (L[i].id <= R[j].id)
            a[k++] = L[i++];
        else
            a[k++] = R[j++];
    }
    while (i < n1)
        a[k++] = L[i++];
    while (j < n2)
        a[k++] = R[j++];

    delete[] L;
    delete[] R;
}

void mergeSortById(Student a[], int left, int right)
{
    if (left < right)
    {
        int mid = (left + right) / 2;
        mergeSortById(a, left, mid);
        mergeSortById(a, mid + 1, right);
        merge(a, left, mid, right);
    }
}

// ---- Binary search by ID (array MUST be sorted by ID), O(log n) ----
int binarySearchById(Student a[], int n, int id, int &steps)
{
    int low = 0, high = n - 1;
    steps = 0;
    while (low <= high)
    {
        int mid = (low + high) / 2;
        steps++;
        cout << "   Step " << steps << ": low=" << low << " mid=" << mid
             << " high=" << high << "  (a[mid].id = " << a[mid].id << ")" << endl;
        if (a[mid].id == id)
            return mid;
        if (a[mid].id < id)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return -1;
}

// recursive version of the same idea
int binarySearchRecursive(Student a[], int low, int high, int id)
{
    if (low > high)
        return -1;
    int mid = (low + high) / 2;
    if (a[mid].id == id)
        return mid;
    if (a[mid].id < id)
        return binarySearchRecursive(a, mid + 1, high, id);
    return binarySearchRecursive(a, low, mid - 1, id);
}

// ---- Linear search by name, O(n) - works on unsorted data ----
int linearSearchByName(Student a[], int n, string name)
{
    for (int i = 0; i < n; i++)
    {
        if (a[i].name == name)
            return i;
    }
    return -1;
}

// ---- Benchmark: bubble sort vs merge sort on random data ----
void runBenchmark()
{
    int sizes[3] = {1000, 5000, 10000};
    srand(time(0));

    cout << "\n  " << "Size" << "\tBubble Sort (ms)\tMerge Sort (ms)" << endl;
    cout << "  ------------------------------------------------------" << endl;

    for (int s = 0; s < 3; s++)
    {
        int n = sizes[s];
        Student* a = new Student[n];
        Student* b = new Student[n];
        for (int i = 0; i < n; i++)
        {
            a[i].id = rand() % 100000;
            a[i].cgpa = 0;
            b[i] = a[i];     // same data for both algorithms
        }

        clock_t start = clock();
        bubbleSortById(a, n);
        double bubbleMs = (double)(clock() - start) * 1000 / CLOCKS_PER_SEC;

        start = clock();
        mergeSortById(b, 0, n - 1);
        double mergeMs = (double)(clock() - start) * 1000 / CLOCKS_PER_SEC;

        cout << "  " << n << "\t" << bubbleMs << "\t\t\t" << mergeMs << endl;

        delete[] a;
        delete[] b;
    }
    cout << "\n  Bubble sort grows like n^2, merge sort like n log n," << endl;
    cout << "  so the gap widens as the number of records increases." << endl;
}

#endif
