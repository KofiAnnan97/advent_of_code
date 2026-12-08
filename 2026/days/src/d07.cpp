#include <iostream>
#include <unordered_map>
#include <set>
#include <vector>
#include <algorithm>
#include <queue>
#include <limits>
#include <cmath>

#include "input.hpp"
#include "conversion.hpp"
#include "logger.hpp"

typedef std::pair<int,int> position;

const string LOCATION_GIVEN = " is at ";
const string RELATIVE = " from ";
const string BETWEEN = " is between ";
const position INVALID = {-1,-1};

void printPair(position pos) {
    cout << "(" << pos.first << "," << pos.second << ")" << endl;
}

void printCoords(unordered_map<string, pair<int, int>> coords) {
    for(auto it = coords.cbegin(); it != coords.cend(); it++) {
        cout << "[" << it->first << "] -> " << it->second.first 
        << "," << it->second.second << ")\n";
    }
}

std::pair<int, int> getPos(string posStr) {
    vector<string> pos = Input::parseLineWithDelimiter(posStr, ",");
    return { Converter::str2Int(pos[0]), Converter::str2Int(pos[1]) };
}

set<string> getInstructionNodes(string line) {
    if(line.find(LOCATION_GIVEN) != string::npos) {
        vector<string> instruction = Input::parseLineWithDelimiter(line, LOCATION_GIVEN);
        return {instruction.at(0)};
       
    } else if (line.find(RELATIVE) != string::npos) {
        vector<string> instruction = Input::parseLineWithDelimiter(line, RELATIVE);
        vector<string> relative = Input::parseLineWithDelimiter(instruction[0], " is ");
        return {relative[0], instruction[1]};
    } else if(line.find(BETWEEN) != string::npos) {
        vector<string> instruction = Input::parseLineWithDelimiter(line, BETWEEN);
        vector<string> endpoints = Input::parseLineWithDelimiter(instruction[1], " and ");
        return {instruction[0], endpoints[0], endpoints[1]};
    }

    return {};
}

vector<string> getRequiredLines(vector<string> lines, string target) {
    vector<bool> selected(lines.size(), false);
    queue<string> q;
    set<string> visited;

    q.push(target);
    do {
        string curr = q.front();
        q.pop();
        for(int i = 0; i < lines.size(); i++) {
            auto iNodes = getInstructionNodes(lines[i]);
            if(!iNodes.empty() && iNodes.find(curr) != iNodes.end()) {
                selected[i] = true;
                for(auto i : iNodes) {
                    if(visited.find(i) == visited.end()) {
                        q.push(i);
                        visited.insert(i);
                    }
                }
            }
        }
    } while (!q.empty());

    vector<string> needed;
    for(int j = 0; j < lines.size(); j++) {
        if(selected[j]) {
            needed.push_back(lines[j]);
        }
    }

    return needed;
}

// vector<double> getCoefficients(string line) {
//     vector<double> coeff = {};
//     if(line.find(LOCATION_GIVEN) != string::npos) {
//         vector<string> instruction = Input::parseLineWithDelimiter(line, LOCATION_GIVEN);
//         vector<string> pos = Input::parseLineWithDelimiter(instruction[1], ",");
//         coeff = {Converter::str2Double(pos[0]), Converter::str2Double(pos[1])};
//         // return {instruction.at(0)};
       
//     } else if (line.find(RELATIVE) != string::npos) {
//         vector<string> instruction = Input::parseLineWithDelimiter(line, RELATIVE);
//         vector<string> parts = Input::parseLineWithDelimiter(instruction[0], " is ");
//         vector<string> relative = Input::parseLineWithDelimiter(parts[0], ",");
//         coeff = {Converter::str2Double(relative[0]), Converter::str2Double(relative[1])};
//         // return {relative[0], instruction[1]};
//     } else if(line.find(BETWEEN) != string::npos) {
//         vector<string> instruction = Input::parseLineWithDelimiter(line, BETWEEN);
//         vector<string> endpoints = Input::parseLineWithDelimiter(instruction[1], " and ");
        
//         // return {instruction[0], endpoints[0], endpoints[1]};
//     }

//     return coeff;
// }

position findLocationGaussElim(vector<string>& lines, string target) {
    position targetPos = INVALID;
    // TODO : Write gaussian elimination code here
    return targetPos;
}

position findLocation(vector<string>& lines, string target) {
    unordered_map<string, position> nodes;

    do {
        bool nodesUpdated = false;
        for(auto it = lines.begin(); it != lines.end();){
            if(it->find(LOCATION_GIVEN) != string::npos) {
                vector<string> vals = Input::parseLineWithDelimiter(*it, LOCATION_GIVEN);
                nodes[vals.at(0)] = getPos(vals.at(1));
                it = lines.erase(it);
                nodesUpdated = true;
            } else if (it->find(RELATIVE) != string::npos) {
                vector<string> vals = Input::parseLineWithDelimiter(*it, RELATIVE);
                vector<string> relPos = Input::parseLineWithDelimiter(vals.at(0), " is ");
                auto update = getPos(relPos.at(1));
                if(nodes.find(vals.at(1)) != nodes.end() && nodes.find(relPos.at(0)) == nodes.end()) {
                    nodes[relPos.at(0)] = {nodes[vals.at(1)].first + update.first, nodes[vals.at(1)].second + update.second};
                    it = lines.erase(it);
                    nodesUpdated = true;
                } else if(nodes.find(relPos.at(0)) != nodes.end() && nodes.find(vals.at(1)) == nodes.end()) {
                    nodes[vals.at(1)] = {nodes[relPos.at(0)].first - update.first, nodes[relPos.at(0)].second - update.second};
                    it = lines.erase(it);
                    nodesUpdated = true;
                } else {
                    ++it;
                }
            } else if(it->find(BETWEEN) != string::npos) {
                vector<string> vals = Input::parseLineWithDelimiter(*it, BETWEEN);
                vector<string> betweenPos = Input::parseLineWithDelimiter(vals[1], " and ");
                auto a = nodes.find(betweenPos.at(0)) != nodes.end() ? nodes[betweenPos.at(0)] : INVALID; 
                auto b = nodes.find(betweenPos.at(1)) != nodes.end() ? nodes[betweenPos.at(1)] : INVALID;
                auto c = nodes.find(vals.at(0)) != nodes.end() ? nodes[vals.at(0)] : INVALID;
                if(a != INVALID && b != INVALID && c == INVALID) {
                    nodes[vals[0]] = {(a.first+b.first)/2, (a.second+b.second)/2};
                    it = lines.erase(it);
                    nodesUpdated = true;
                } else if(c != INVALID && a != INVALID && b == INVALID) {
                    nodes[betweenPos.at(1)] = {2*c.first - a.first, 2*c.second - a.second};
                    it = lines.erase(it);
                    nodesUpdated = true;
                } else if(c != INVALID && b != INVALID && a == INVALID) {
                    nodes[betweenPos.at(0)] = {2*c.first - b.first, 2*c.second - b.second};
                    it = lines.erase(it);
                    nodesUpdated = true;
                } else {
                    ++it;
                }
            } else {
                ++it;
            }
        }
        if(!nodesUpdated) {
            if(nodes.find(target) == nodes.end()) {
                 cerr << "Could not reach taget" << endl;
            }
            return INVALID;
        }
    } while(nodes.find(target) == nodes.end());

    // printCoords(nodes);
    return nodes[target];
}

std::pair<int, int> part_a(vector<string> lines) {
    string target = "SHOVEL";
    auto reqLines = getRequiredLines(lines, target);
    return findLocation(reqLines, target);
}


position part_b (vector<string> lines) {
    string target = "X";
    vector<string> reqLines = getRequiredLines(lines, target);
    Logger::printVector(reqLines);
    return findLocationGaussElim(reqLines, target);
}

int main() {
    Logger::printTitle("Day 7: Lava Flows");

    // Part A
    vector<string> lines = Input::getLines(".\\data\\07.txt");
    auto resulta =  part_a(lines);
    cout << "Part A Output: " << resulta.first  << "," <<resulta.second << endl;
    // Expected output: 19959,11185


    // Part B
    // lines = Input::getLines(".\\data\\07.txt");
    // auto resultb = part_b(lines);
    // cout << "Part B Output: " << resultb.first  << "," <<resultb.second << endl;
    // Expected output: 

    return 0;
}