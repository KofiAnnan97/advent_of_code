#ifndef LOGGER_H
#define LOGGER_H

#include <vector>
#include <string>

using namespace std;

class Logger {
    public:
        static void printTitle(string title);
        static void printVector(vector<string> data);
        static void printVector(vector<int> data);
};

#endif //LOGGER_H