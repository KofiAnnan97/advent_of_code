#include <iostream>

#include "logger.hpp"

void Logger::printTitle(string title) {
    int width = title.length() + 4;
    cout << "+" << string(width-2, '-') << "+" << endl;
    cout << "| " << title << " |" << endl;
    cout << "+" << string(width-2, '-') << "+" << endl;
}

void Logger::printVector(vector<string> data) {
    for(string d: data) {
        cout << d << endl;
    }
}

void Logger::printVector(vector<int> data) {
    cout << "{ ";
    for(int d: data) {
        cout << d << " ";
    }
    cout << "}\n";
}