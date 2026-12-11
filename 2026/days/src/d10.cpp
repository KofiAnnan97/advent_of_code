#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdint>

#include "input.hpp"
#include "conversion.hpp"
#include "logger.hpp"
#include "a_star.hpp"

using namespace std;

const char PATH = '.';
const char CRYSTAL = '#';
const char ROBOT = '@';
const char SHELTER = 'S'; 


int getBotCount(string line) {
    int count = 0;
    for(char c: line) {
        if(c == ROBOT) {
            count++;
        }
    }
    return count;
}

vector<vector<string>> getRegion(vector<string> lines) {
    vector<vector<string>> regions;
    vector<string> region = {};
    for(string s: lines) {
        if(s.empty()){
            regions.push_back(vector<string>(region));
            region.clear();
            continue;
        }
        region.push_back(s);
    }
    regions.push_back(region);
    // for(auto r: regions) {
    //     Logger::printVector(r);
    //     cout << "\n";
    // }
    return regions;
}

vector<vector<string>> getIndividualMazes(vector<string> map) {
    map.erase(map.begin());
    map.pop_back();
    int botCount = getBotCount(map[0]);
    int mazeWidth = (map[0].length()-botCount-1)/botCount; 
    vector<vector<string>> mazeStrs(botCount, vector<string>{});
    for(int j = 0; j < map.size(); j++) {
        int mazeIdx = 0;
        int cellIdx = 0;
        mazeStrs[mazeIdx].push_back("");
        for(int i = 1; i < map[j].length()-1; i++) {
            if(cellIdx == mazeWidth && map[j][i] == '#') {
                cellIdx = 0;
                mazeIdx++;
                mazeStrs[mazeIdx].push_back("");
                continue;
            }
            mazeStrs[mazeIdx][j] += map[j][i];
            cellIdx++;
        }
    }
    return mazeStrs;
}

Graph getGraph(vector<string> mazeStr) {
    Graph maze;
    for(int row = 0; row < mazeStr.size(); row++) {
        for(int col = 0; col < mazeStr[row].length(); col++) {
            auto node = cell{col, row};
            if(mazeStr[row][col] == CRYSTAL) {
                continue;
            }
            if(mazeStr[row][col] == ROBOT){
                maze.root = {col, row};
            } else if(mazeStr[row][col] == SHELTER){
                maze.end = {col, row};
            }
            maze.add_node(node);
            
            // Up
            if (row > 0 && mazeStr[row - 1][col] != CRYSTAL) {
                maze.add_edge(node, cell{col, row - 1}, 1);
            }
            // Down
            if (row + 1 < mazeStr.size() && mazeStr[row + 1][col] != CRYSTAL) {
                maze.add_edge(node, cell{col, row + 1}, 1);
            }
            // Left
            if (col > 0 && mazeStr[row][col - 1] != CRYSTAL) {
                maze.add_edge(node, cell{col - 1, row}, 1);
            }
            // Right
            if (col + 1 < mazeStr[row].size() && mazeStr[row][col + 1] != CRYSTAL) {
                maze.add_edge(node, cell{col + 1, row}, 1);
            }
            // // Up-left
            // if (row > 0 && col > 0 && mazeStr[row - 1][col - 1] != CRYSTAL) {
            //     maze.add_edge(node, cell{col - 1, row - 1}, 2);
            // }
            // // Up-right
            // if (row > 0 && col + 1 < mazeStr[row - 1].size() &&
            //     mazeStr[row - 1][col + 1] != CRYSTAL) {
            //     maze.add_edge(node, cell{col + 1, row - 1}, 2);
            // }
            // // Down-left
            // if (row + 1 < mazeStr.size() && col > 0 &&
            //     mazeStr[row + 1][col - 1] != CRYSTAL) {
            //     maze.add_edge(node, cell{col - 1, row + 1}, 2);
            // }
            // // Down-right
            // if (row + 1 < mazeStr.size() && col + 1 < mazeStr[row + 1].size() &&
            //     mazeStr[row + 1][col + 1] != CRYSTAL) {
            //     maze.add_edge(node, cell{col + 1, row + 1}, 2);
            // }
        }
    }
    return maze;
}

long long part_a(vector<string>& lines) {
    vector<vector<string>> regions = getRegion(lines);
    vector<vector<string>> mazeStrs;
    long long fewestTotalInstructions = 1;
    for(auto m: regions) {
        auto mapMazes = getIndividualMazes(m);
        long long regionDist = 0;
        for(auto m: mapMazes){
            auto g = getGraph(m);
            auto solver = AStar(g);
            solver.solve(g.root, g.end);
            auto results = solver.reconstruct_path(g.root, g.end);
            // cout << "Maze movements: " << results.first.size() << endl;
            regionDist += results.first.size();
        }
        // cout << "\t Region movements: " << regionDist << endl;
        fewestTotalInstructions *= regionDist;
    }
    return fewestTotalInstructions;
}

long long part_b (vector<string> lines) {
    vector<vector<string>> regions = getRegion(lines);
    vector<vector<string>> mazeStrs;
    long long fewestTotalInstructions = 1;
    for(auto m: regions) {
        auto mapMazes = getIndividualMazes(m);
        long long regionDist = 0;
        for(auto m: mapMazes){
            auto g = getGraph(m);
            // auto solver = AStar(g);
            // solver.solve(g.root, g.end);
            // auto results = solver.reconstruct_path(g.root, g.end);
            // // cout << "Maze movements: " << results.first.size() << endl;
            // regionDist += results.first.size();
        }
        // cout << "\t Region movements: " << regionDist << endl;
        fewestTotalInstructions *= regionDist;
    }
    return fewestTotalInstructions;
}

int main() {
    Logger::printTitle("Day 10: Icy Expanse");

    // Part A
    vector<string> lines = Input::getLines(".\\data\\10.txt");
    auto resulta = part_a(lines);
    cout << "Part A Output: " << resulta << endl;
    // Expected output: 31054233600

    // Part B
    lines = Input::getLines(".\\data\\s10.txt");
    auto resultb = part_b(lines);
    cout << "Part B Output: " << resultb << endl;
    // Expected output: 

    return 0;
}