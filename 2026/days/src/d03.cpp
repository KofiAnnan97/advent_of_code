#include <iostream>
#include <vector>

#include "input.hpp"
#include "conversion.hpp"
#include "logger.hpp"

const char TREE = '#';

bool checkRotatableBoxEdges(vector<string> &map, int x, int y, int size, int rotation) {
    // Current position must be a tree
    if (map[y][x+rotation] != TREE) {
        return false;
    }
    
    // Right edge must be a tree
    if (map[y+rotation][x + size] != TREE) {
        return false;
    }

    // Bottom edge must be a tree
    if (map[y + size - rotation][x] != TREE) {
        return false;
    }

    // Bottom right corner must be a tree
    if (map[y + size][x + size - rotation] != TREE) {
        return false;
    }

    return true;
}

int part_a(vector<string> lines) {
    int boxCount = 0;
    int size = 1;

    while(size <= lines.size()) {
        for(int y = 0; y < lines.size(); y++) {
            if (y + size >= lines.size()){
                break;
            }

            for(int x = 0; x < lines[y].size(); x++) {
                if (x + size >= lines[y].size()){
                    break;
                }

                if(checkRotatableBoxEdges(lines, x, y, size, 0)) {
                    // cout << "Found box of size " << size << " at (" << x << ", " << y << ")" << endl;
                    boxCount++;
                }
            }
        }
        size++;
    }
    return boxCount;
}

int part_b (vector<string> lines) {
    int boxCount = 0;
    int size = 1;

    while(size <= lines.size()) {
        for(int y = 0; y < lines.size(); y++) {
            if (y + size >= lines.size()){
                break;
            }

            for(int x = 0; x < lines[y].size(); x++) {
                if (x + size >= lines[y].size()){
                    break;
                }
                
                int rotation = 0;
                while(rotation < size){
                    if(checkRotatableBoxEdges(lines, x, y, size, rotation)) {
                        //cout << "Found rotatable box of size " << size << " at (" << x << ", " << y << ") with rotation " << rotation << endl;
                        boxCount++;
                    }
                    rotation++;
                }
            }
        }
        size++;
    }

    return boxCount;
}

int main() {
    Logger::printTitle("Day 3: Foggy Forest");

    // Part A
    vector<string> lines = Input::getLines(".\\data\\03.txt");
    int resulta =  part_a(lines);
    cout << "Part A Output: " << resulta << endl;
    // Expected output: 361

    // Part B
    lines = Input::getLines(".\\data\\03.txt");
    int resultb = part_b(lines);
    cout << "Part B Output: " << resultb << endl;
    // Expected output: 1880

    return 0;
}