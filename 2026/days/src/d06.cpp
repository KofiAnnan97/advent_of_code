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

enum class Transform {
    FLIP_X,
    FLIP_Y,
    ROTATE
};

const string EDGE = "-";

void printMap(unordered_map<int, set<int>> map) {
    for(auto it = map.cbegin(); it != map.cend(); it++) {
        cout << "[" << it->first << "] -> { ";
        for(int v: it->second){
            cout << v << " ";
        }
        cout << "}\n";
    }
}

void printCoords(unordered_map<int, pair<int, int>> coords) {
    for(auto it = coords.cbegin(); it != coords.cend(); it++) {
        cout << "[" << it->first << "] -> (" << it->second.first 
        << "," << it->second.second << ")\n";
    }
}

 unordered_map<int, set<int>> getMap(vector<string> connections) {
    unordered_map<int, set<int>> map;
    for(string line: connections){
        vector<string> parts = Input::parseLineWithDelimiter(line, EDGE);
        int node = Converter::str2Int(parts[0]);
        if(map.find(node) == map.end()){
            map[node] = {};
        }
        vector<string> edges = Input::parseLineWithDelimiter(parts[1], ",");
        for(string edge: edges){
            int val = Converter::str2Int(edge);
            map[node].insert(val);
            if(map.find(val) == map.end()) {
                map[val] = {};
            }
            map[val].insert(node);
        }
    }
    return map;
 }

int getCenter(const unordered_map<int, set<int>>& graph) {
    unordered_map<int, set<int>> temp = graph;
    int middleNode = -1;
    // printMap(map);
    // cout << "Map size: " << map.size() << endl;

    do {
        vector<int> deleted;
        if(temp.empty()) {
            cerr << "Map is empty" << endl;
            break;
        }
        for(auto it = temp.begin(); it != temp.end();) {
            if(it->second.size() < 4){
                deleted.push_back(it->first);
                temp.erase(it++);
            } else {
                ++it;
            }
        }

        if(deleted.empty()) {
            if(temp.size() != 1) {
                cerr << "Expected one center, but " << temp.size()
                << " nodes remain" << endl; 
                printMap(temp);
            }
            break;
        }

        for(auto it = temp.begin(); it != temp.end(); it++) {
            for(int v: deleted) {
                temp[it->first].erase(v);
            }
        }
        // deleted.clear();
        // printMap(map);
        // cout << "Map size: " << map.size() << endl;
    } while(temp.size() > 1);

    middleNode = temp.begin()->first;
    temp.clear();
    return middleNode;
}

int getDistance(unordered_map<int, set<int>> map, int from, int to) {
    unordered_map<int, int> dists;
    queue<int> q;

    dists[from] = 0;
    q.push(from);

    while(!q.empty()) {
        int node = q.front();
        q.pop();

        if(node == to) {
            return dists.at(node);
        }
        for(int neighbor : map.at(node)) {
            if(dists.find(neighbor) == dists.end()) { 
                dists[neighbor] = dists.at(node) + 1;
                q.push(neighbor);
            }
        }
    }
    return -1;
}

int getAdjacentCorner(unordered_map<int, set<int>>& map, vector<int> corners, int from) {
    int smallestDist = 10000000;
    int smallestCorner = -1;
    for(auto c: corners) {
        if(c != from) {
            int dist = getDistance(map, from, c);
            if(smallestDist > dist) {
                smallestCorner = c;
                smallestDist = dist;
            }
        }
    }
    return smallestCorner;
}

std::pair<int,int> transformPos(std::pair<int,int> pos, int size, Transform t) {
    std::pair<int,int> newPos;
    if(t == Transform::FLIP_X) {
        newPos.first = size - pos.first;
        newPos.second = pos.second;
    } else if(t == Transform::FLIP_Y) {
        newPos.first = pos.first;
        newPos.second = size - pos.second;
    } else if(t == Transform::ROTATE) {
        newPos.first = pos.second;
        newPos.second = size - pos.first;
    } else {
        newPos = {-1,-1};
    }
    // cout << "(" << newPos.first << "," << newPos.second << ")" << endl;
    return newPos;
}

void transformMap(unordered_map<int, std::pair<int,int>> coords, int size, Transform t) {
    for(auto c: coords) {
        c.second = transformPos(c.second, size, t);
    }
}


int part_a(vector<string> lines) {
    int middleNode = -1;
    unordered_map<int, set<int>> map = getMap(lines);
    return getCenter(map);
}


std::pair<int,int> part_b (vector<string> lines) {
    unordered_map<int, std::pair<int,int>> locked = {
        {1, {47,30}},
        {2, {29,59}},
        {3, {56,35}}
    };
    vector<int> desired = {1, 2, 3, 2026};
    
    unordered_map<int, set<int>> map = getMap(lines);
    int size = 2*(sqrt(map.size())-1);
    unordered_map<int, std::pair<int,int>> coordinates;

    vector<int> corners;
    for(const auto [node, edges] : map) {
        if(edges.size() == 2) {
            corners.push_back(node);
        }
    }

    int nextCorner = getAdjacentCorner(map, corners, corners[0]);
    // for(const auto [node, edges] : map) {
    //     int xDist = getDistance(map, corners[0], node);
    //     int yDist = getDistance(map, nextCorner, node);
    //     coordinates[node] = {xDist, yDist};
    // }
    for(auto n : desired) {
        int xDist = getDistance(map, corners[0], n);
        int yDist = getDistance(map, nextCorner, n);
        coordinates[n] = {xDist, yDist};
    }

    printCoords(coordinates);
    for(auto it = locked.begin(); it != locked.end(); ++it) {
        int dx = it->second.first - coordinates[it->first].first;
        int dy = it->second.second - coordinates[it->first].second;
        float b = it->second.second - float(dy/dx)*it->second.first;
            // cout << "Curr Pos[" << it->first << "]: (" << it->second.first << "," << it->second.first << ")\n";
        }

    // cout << coordinates.size() << endl;
    // bool allLockedCorrect = false;
    // while(!allLockedCorrect) {
    //     for(auto it = locked.begin(); it != locked.end(); ++it) {
    //         // cout << "Curr Pos[" << it->first << "]: (" << it->second.first << "," << it->second.first << ")\n";
    //         if(transformPos(it->second, size, Transform::FLIP_X) == locked[it->first]) {
    //             transformMap(coordinates, size, Transform::FLIP_X);
    //         } else if(transformPos(it->second, size, Transform::FLIP_Y) == locked[it->first]) {
    //             transformMap(coordinates, size, Transform::FLIP_Y);
    //         } else {
    //             transformMap(coordinates, size, Transform::ROTATE);
    //         }
    //     }
    //     allLockedCorrect = true;
    //     for(const auto [key, pos] : coordinates) {
    //         if(pos != locked[key]) {
    //             allLockedCorrect = false;
    //             break;
    //         }
    //     }
    // }

    return coordinates[2026];
}

int main() {
    Logger::printTitle("Day 6: Obscured Airfield");

    // Part A
    vector<string> lines = Input::getLines(".\\data\\06.txt");
    int resulta =  part_a(lines);
    cout << "Part A Output: " << resulta << endl;
    // Expected output: 1365


    // Part B
    lines = Input::getLines(".\\data\\06.txt");
    // std::pair<int, int> resultb = part_b(lines);
    // cout << "Part B Output: " << resultb.first  << "," <<resultb.second << endl;
    // Expected output: 

    return 0;
}