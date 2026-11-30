#ifndef INPUT_H
#define INPUT_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

class Input {
    public:
        static vector<string> getLines(string filepath);
        static int str2Int(string str);
        static double str2Double(string str);
        static float str2Float(string str);
        static long str2Long(string str);
};

#endif //INPUT_H