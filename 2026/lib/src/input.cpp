#include "input.hpp"

vector<string> Input::getLines(string filepath){
    vector<string> lines = {};
    ifstream inFile(filepath);

    if (!inFile) {
        cerr << "Unable to open file: " << filepath << endl;
    }

    string line;
    while(getline(inFile, line)) {
        lines.push_back(line);
    }
    inFile.close();
    return lines;
}
