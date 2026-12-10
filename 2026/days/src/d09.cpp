#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <unordered_map>
#include <array>

#include "input.hpp"
#include "conversion.hpp"
#include "logger.hpp"

using namespace std;

const char OBSTACLE = '#';
const char DAMAGED = '.';
const char VERTICAL = '|';
const char HORIZONTAL = '-';
const char BELOW_RIGHT = 'F';
const char BELOW_LEFT = '7';
const char ABOVE_RIGHT = 'L';
const char ABOVE_LEFT = 'J';

struct PossibleConnections {
    bool top, bottom, left, right;
};

enum ConnectionRequired {
    REQUIRED,
    NOT_REQUIRED
};

const unordered_map<char, PossibleConnections> traceConnections = {
    { VERTICAL, {true, true, false, false}},
    { HORIZONTAL, {false, false, true, true}},
    { BELOW_RIGHT, {false, true, false, true}},
    { BELOW_LEFT, {false, true, true, false}},
    { ABOVE_RIGHT, {true, false, false, true}},
    { ABOVE_LEFT, {true, false, true, false}},
    { OBSTACLE, {false, false, false, false}}
};

const array<char, 6> possibleTraces = {
    BELOW_RIGHT, BELOW_LEFT, ABOVE_RIGHT,
    ABOVE_LEFT, HORIZONTAL, VERTICAL
};

unordered_map<char, long> basePrintTimes = {
    {VERTICAL, 2},
    {HORIZONTAL, 3},
    {BELOW_RIGHT, 5},
    {BELOW_LEFT, 7},
    {ABOVE_RIGHT, 11},
    {ABOVE_LEFT, 13}
};

long long calcBoardPrintTime(vector<string> board) {
    long long printTime = 0;
    for(int row = 0; row < board.size(); row++) {
        for(int col = 0; col < board[row].length(); col++) {
            auto trace = board[row][col];
            if(trace != DAMAGED || trace != DAMAGED) {
                printTime += basePrintTimes[trace] * (1 + row + ( 1000 * col));
            }    
        }
    }
    return printTime;
}

bool canSideConnect(bool connectsFrom, char neighbor, bool PossibleConnections::*connectsTo) {
    if(neighbor == DAMAGED) return true;
    else if(neighbor == OBSTACLE) return !connectsFrom;
    return connectsFrom == traceConnections.at(neighbor).*connectsTo;
}

char determineTraceLazy(vector<string>& board, int i, int j) {
    char top, bottom, left, right;
    if(j - 1 < 0 ) {
        top = OBSTACLE;
    } else {
        top = board[j-1][i];
    }
    if (j + 1 > board.size()-1) {
        bottom = OBSTACLE;
    } else {
        bottom = board[j+1][i];
    }
    if(i - 1 < 0) {
        left = OBSTACLE;
    } else {
        left = board[j][i-1];
    }
    if(i+1 > board[j].length()-1) {
        right = OBSTACLE;
    } else {
        right = board[j][i+1];
    }

     for (auto trace: possibleTraces) {
        auto pc = traceConnections.at(trace);

         if(canSideConnect(pc.top, top, &PossibleConnections::bottom) &&
            canSideConnect(pc.bottom, bottom, &PossibleConnections::top) &&
            canSideConnect(pc.left, left, &PossibleConnections::right) &&
            canSideConnect(pc.right, right, &PossibleConnections::left)
        ) {
            return trace;
        }
    }
    return DAMAGED;
}

char determineTrace(vector<string>& board, int i, int j){
    char top, bottom, left, right;
    if(j - 1 < 0 ) {
        top = OBSTACLE;
    } else {
        top = board[j-1][i];
    }
    if (j + 1 > board.size()-1) {
        bottom = OBSTACLE;
    } else {
        bottom = board[j+1][i];
    }
    if(i - 1 < 0) {
        left = OBSTACLE;
    } else {
        left = board[j][i-1];
    }
    if(i+1 > board[j].length()-1) {
        right = OBSTACLE;
    } else {
        right = board[j][i+1];
    }

    char choosenTrace = DAMAGED;

    for (auto trace: possibleTraces) {
        auto pc = traceConnections.at(trace);
        if(!canSideConnect(pc.top, top, &PossibleConnections::bottom) ||
            !canSideConnect(pc.bottom, bottom, &PossibleConnections::top) ||
            !canSideConnect(pc.left, left, &PossibleConnections::right) ||
            !canSideConnect(pc.right, right, &PossibleConnections::left)
        ) {
            continue;
        }

        if(choosenTrace != DAMAGED) return DAMAGED;
        choosenTrace = trace;
    }
    return choosenTrace;
}

void initialRepair(vector<string>& lines) {
    bool traceUpdated = false;
    do {
        traceUpdated = false;
        for(int j = 0; j < lines.size(); j++) {
            for(int i = 0; i < lines[j].length(); i++) {
                auto pt = lines[j][i];
                if(pt != DAMAGED) continue;
             
                auto trace = determineTrace(lines, i, j);
                if(trace != DAMAGED) {
                    lines[j][i] = trace;
                    traceUpdated = true;
                }
            }
        }
    } while(traceUpdated);
    // Logger::printVector(lines);
}

long long part_a(vector<string>& lines) {
    initialRepair(lines);
    long long printTime = calcBoardPrintTime(lines);
    return printTime;
}

long long part_b (vector<string> lines) {
    initialRepair(lines);
    Logger::printVector(lines);
    // cout << "\n";
    // bool noDamagedTraces = false;
    // do {
    //     noDamagedTraces = true;
    //     for(int j = 0; j < lines.size(); j++) {
    //         for(int i = 0; i < lines[j].length(); i++) {
    //             auto pt = lines[j][i];
    //             if(pt != DAMAGED) continue;
             
    //             auto trace = determineTraceLazy(lines, i, j);
    //             if(trace != DAMAGED) {
    //                 lines[j][i] = trace;
    //             } else {
    //                 //  noDamagedTraces = true;
    //             }
    //         }
    //     }
    // } while(!noDamagedTraces);
    // Logger::printVector(lines);
    long long printTime = calcBoardPrintTime(lines);
    return printTime;
}

int main() {
    Logger::printTitle("Day 9: Peaceful Parlor");

    // Part A
    vector<string> lines = Input::getLines(".\\data\\09.txt");
    auto resulta =  part_a(lines);
    cout << "Part A Output: " << resulta << endl;
    // Expected output: 8033657479

    // Part B
    lines = Input::getLines(".\\data\\s09.txt");
    auto resultb = part_b(lines);
    cout << "Part B Output: " << resultb << endl;
    // Expected output: 

    return 0;
}