#ifndef UTILS_H
#define UTILS_H

#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

// Reads an integer safely (re-asks if the user types letters)
int readInt(string prompt)
{
    int x;
    cout << prompt;
    while (!(cin >> x))
    {
        if (cin.eof())
            exit(0);   // input closed: stop the program
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "  Invalid number. " << prompt;
    }
    cin.ignore(1000, '\n');
    return x;
}

float readFloat(string prompt)
{
    float x;
    cout << prompt;
    while (!(cin >> x))
    {
        if (cin.eof())
            exit(0);   // input closed: stop the program
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "  Invalid number. " << prompt;
    }
    cin.ignore(1000, '\n');
    return x;
}

string readLine(string prompt)
{
    string s;
    cout << prompt;
    getline(cin, s);
    return s;
}

void pauseScreen()
{
    cout << "\nPress Enter to continue...";
    string dummy;
    getline(cin, dummy);
}

void printTitle(string title)
{
    cout << "\n==================================================\n";
    cout << "   " << title << "\n";
    cout << "==================================================\n";
}

#endif
