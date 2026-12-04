#include <iostream>
#include <unordered_set>
#include <vector>
#include <algorithm>

#include "input.hpp"
#include "conversion.hpp"
#include "logger.hpp"

const char CORRUPTED = '?';

bool doSegmentsCollide(string a, string b) {
    for(int i = 0; i < a.length(); i++) {
        if(a[i] != b[i] && a[i] != CORRUPTED && b[i] != CORRUPTED) {
            return true;
        }
    }
    return false;
}

int getSmallestBarCodeNum(string &line) { 
    int size = 1;
    while(size < line.length()) {
        vector<string> segments;
        int segmentSize = (size + line.length() -1)/size;
        for(int i = 0; i < line.length(); i+=size){
            if(i+size >= line.length()) {
                segments.push_back(line.substr(i, line.length()-i));
            } else {
                segments.push_back(line.substr(i, size));
            }
            
        }
        
        string lastSegment = segments[segments.size()-1];
        if(lastSegment.length() != size){
            for(int j = lastSegment.length(); j < size; j++) {
                segments[segments.size()-1] += CORRUPTED;
            }
        }
        // printf("First segment: %s of length %d\n", segments[0].c_str(), segments[0].length());
        bool collision = false;
        for(int k = 0; k < segments.size()-1; k++){
            for(int l = k+1;  l < segments.size(); l++) {
                if(doSegmentsCollide(segments[k], segments[l])){
                    // printf("Collision: '%s' v. '%s'\n", segments[k].c_str(), segments[l].c_str());
                    size++;
                    collision = true;
                    break;
                }
            }
            if(collision) {
                break;
            }
        }
        if(!collision) {
            break;
        }
    }
    return size;
}

int part_a(vector<string> lines) {
    int smallestBarCodeNums = 0;
    for (string line : lines) {
        smallestBarCodeNums += getSmallestBarCodeNum(line);
    }
    return smallestBarCodeNums;
}


int part_b (vector<string> lines) {
    string bigBarCode = "";
    for(string line: lines) {
        bigBarCode += line;
    }
    return getSmallestBarCodeNum(bigBarCode);
}

int main() {
    Logger::printTitle("Day 4: Perilous Pier");

    // Part A
    vector<string> lines = Input::getLines(".\\data\\04.txt");
    int resulta =  part_a(lines);
    cout << "Part A Output: " << resulta << endl;
    // Expected output: 8001

    // Part B
    lines = Input::getLines(".\\data\\04.txt");
    int resultb = part_b(lines);
    cout << "Part B Output: " << resultb << endl;
    // Expected output: 1597

    return 0;
}