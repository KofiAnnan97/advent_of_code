#include <iostream>
#include <unordered_map>
#include <vector>
#include <algorithm>

#include "input.hpp"
#include "conversion.hpp"

const int MAX_DISTANCE = 6;

int traverse(string line, string series) {
    if(line.empty()) {
        return 0;
    }

    int distance = 0;
    int index = 0;
    int prev_idx = 0;
    int curr_idx = 0;
    while(index < line.size()) {
        if(line[index] == series[curr_idx%series.length()] && curr_idx != prev_idx) {
            distance += abs(curr_idx - prev_idx);
            prev_idx = curr_idx;
            index++;
        }
        curr_idx++;

        if(index >= line.size()) {
            break;
        }
    }
    return distance;
}

int part_a(string line, string series) {
    int distance = traverse(line, series);
    return distance;
}


int part_b (string line, string series) {
    // printf("Line: %s\n", line.c_str());
    std::unordered_map<char, int> series_values = {{'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5}};
    string new_line = "";
    int idx = 0;
    char prev_val = 'r';
    while (line.length() > 0) {
        if (line[idx] == prev_val) {
            line.erase(idx, 1);
            new_line += prev_val;
        } else {
            idx++;
        }

        if(line.length() == 0) {
            break;
        }

        if(idx >= line.length()) {
            while (line.find(prev_val) == string::npos) {
                int next_val_idx = series_values[prev_val] - 1;
                if (next_val_idx < 0) {
                    next_val_idx = series.length() - 1;
                }
                prev_val = series[next_val_idx];
            }
            idx = 0;
        }
    }
    // printf("New Line: %s\n", new_line.c_str());
    int distance = traverse(new_line, series);
    return distance;
}

int main() {
    Input::printTitle("Day 2: Fulminating Farmland");
    string series = "roygbv"; 

    // Part A
    vector<string> lines = Input::getLines(".\\data\\02.txt");
    int resulta =  part_a(lines[0], series);
    cout << "Part A Output: " << resulta << endl;
    // Expected output: 3660

    // Part B
    lines = Input::getLines(".\\data\\02.txt");
    int resultb = part_b(lines[0], series);
    cout << "Part B Output: " << resultb << endl;
    // Expected output: 6067

    return 0;
}