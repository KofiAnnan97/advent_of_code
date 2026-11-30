#ifndef CONVERTER_H
#define CONVERTER_H

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Converter {
    public:
        static int str2Int(string str);
        static double str2Double(string str);
        static float str2Float(string str);
        static long str2Long(string str);
};

#endif //CONVERTER_H