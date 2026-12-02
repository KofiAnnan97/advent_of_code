#include <iostream>
#include <fstream>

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

vector<string> Input::parseLineWithDelimiter(string line, string delimiter) {
    vector<string> segments;
    size_t pos = 0;
    while ((pos = line.find(delimiter)) != string::npos) {
        segments.push_back(line.substr(0, pos));
        line.erase(0, pos + delimiter.length());
    }
    segments.push_back(line); // Add the last segment
    return segments;
}

void Input::printTitle(string title) {
    int width = title.length() + 4;
    cout << "+" << string(width-2, '-') << "+" << endl;
    cout << "| " << title << " |" << endl;
    cout << "+" << string(width-2, '-') << "+" << endl;
}
