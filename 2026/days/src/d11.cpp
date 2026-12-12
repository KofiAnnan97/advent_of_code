#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <unordered_set>

#include "input.hpp"
#include "conversion.hpp"
#include "logger.hpp"


using namespace std;

const char GT = '>';
const char LT = '<';
const string PLUS = "+";
const string MINUS = "-";
const char EQ = '=';
const string COND = "if";
const string ACC = "acc";

vector<string> getEquation(string instruction) {
    vector<string> equation = Input::parseLineWithDelimiter(instruction, " ");
    equation.erase(equation.begin(), equation.begin()+2);
    return equation;
}

bool conditionPasses(const vector<string>& equation, long long acc) {
    if(equation.size() == 7) {
        if(equation[5] == std::string(1, LT)) {
            return acc < Converter::str2LL(equation[6]);
        } else if(equation[5] == std::string(1, GT)) {
            return acc > Converter::str2LL(equation[6]);
        }
    }
    return true;
}

long long evalAccumulator(string instruction, long long acc) {
    vector<string> equation = getEquation(instruction);
    bool canEvaluate = conditionPasses(equation, acc);
    auto val = (equation[0] == ACC) ? Converter::str2LL(equation[2]) : Converter::str2LL(equation[0]);
    if(canEvaluate && equation[1] == PLUS) {
        acc += val;
    } else if(canEvaluate && equation[1] == MINUS) {
        if(equation[0] == ACC) acc -= val;
        else acc = val - acc;
    }
    return acc;
}

long long invertAccumulator(const vector<string>& equation, long long matchId) {
    auto val = (equation[0] == ACC) ? Converter::str2LL(equation[2]) : Converter::str2LL(equation[0]);
    if(equation[1] == PLUS) {
        return matchId - val;
    } else if(equation[1] == MINUS) {
        return equation[0] == ACC ? matchId + val : val - matchId;
    }
    cerr << "Failed to get previous value" << endl;
    return -1LL;
}

long long part_a(vector<string>& lines, long long itemNb) {
    long long acc = itemNb;
    for(auto instruction : lines) {
        acc = evalAccumulator(instruction, acc);
    }
    return acc;
}

long long part_b (vector<string> lines, long long matchId) {
    long long acc = matchId;
    unordered_set<long long> possibleIds = {matchId};
    // cout << "Start" << endl;

    // for(auto it = lines.rbegin(); it != lines.rend(); ++it) {
    //     unordered_set<long long> prevIds;
    //     prevIds.reserve(2*possibleIds.size());
    //     vector<string> equation = getEquation(*it);
    //     // cout << instruction << endl;
    //     // cout << "Size: " << equation.size() << endl;
    //     for(auto p: possibleIds) {
    //         // cout << "P: " << p << endl;
    //         bool hasCondition = equation.size() == 7;
    //         if(hasCondition && !conditionPasses(equation, p)) {
    //             // cout << "Condition does not pass" << endl;
    //             prevIds.insert(p);
    //         }

    //         long long x = invertAccumulator(equation, p);
    //         if(!hasCondition || conditionPasses(equation, x)) {
    //             // cout << "X: " << x << endl;
    //             prevIds.insert(x);
    //         } 
    //     }
        
    //     possibleIds = prevIds;
    //     cout << possibleIds.size() << endl;
    //     // acc = evalAccumulator(instruction, acc);
    // }
    // for(auto t: possibleIds) {
    //     cout << t << endl;
    // }
    return possibleIds.size();
}

int main() {
    Logger::printTitle("Day 11: Sprawling Warehouse");

    // Part A
    vector<string> lines = Input::getLines(".\\data\\11.txt");
    long long locId = 2026;
    auto resulta = part_a(lines, locId);
    cout << "Part A Output: " << resulta << endl;
    // Expected output: 27248337

    // Part B
    lines = Input::getLines(".\\data\\11.txt");
    auto resultb = part_b(lines, locId);
    cout << "Part B Output: " << resultb << endl;
    // Expected output: 
    // Not 62

    return 0;
}