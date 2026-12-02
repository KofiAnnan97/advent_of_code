#ifndef INPUT_H
#define INPUT_H

#include <vector>
#include <string>

using namespace std;

class Input {
    public:
        static vector<string> getLines(string filepath);
        static vector<string> parseLineWithDelimiter(string line, string delimiter);
        static void printTitle(string title);
};

#endif //INPUT_H