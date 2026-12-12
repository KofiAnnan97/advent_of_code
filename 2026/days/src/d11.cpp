#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdint>
#include <climits>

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

typedef std::pair<long long, long long> Range;

void printRanges(vector<Range> ranges) {
    for(const auto& r : ranges) {
        cout << "(" << r.first << "," << r.second << ")\n";
    }
}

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

bool clipRangeToCondition(Range& range, const vector<string>& equation, bool conditionalShouldPass) {
    long long threshold = Converter::str2LL(equation[6]);

    if(equation[5] == std::string(1, LT)) {
        if(conditionalShouldPass) {
            if(threshold == LLONG_MIN) return false;
            range.second = min(range.second, threshold-1);
        } else {
            range.first = max(range.first, threshold);
        }
    } else {
        if(conditionalShouldPass) {
            if(threshold == LLONG_MAX) return false;
            range.first = max(range.first, threshold+1);
        } else {
            range.second = min(range.second, threshold);
        }
    }
    return range.first <= range.second;
}

void mergeRanges(vector<Range>& ranges) {
    sort(ranges.begin(), ranges.end());

    vector<Range> merged;
    for(const auto& r : ranges) {
        if(merged.empty()) {
            merged.push_back(r);
            continue;
        }

        auto& last = merged.back();
        bool bordersConnect = last.second != LLONG_MAX && r.first == last.second + 1;

        if(r.first <= last.second || bordersConnect) {
            last.second = max(r.second, last.second);
        } else {
            merged.push_back(r);
        }
    }

    ranges.swap(merged);
}

long long part_a(vector<string>& lines, long long itemNb) {
    long long acc = itemNb;
    for(auto instruction : lines) acc = evalAccumulator(instruction, acc);
    return acc;
}

long long part_b (vector<string> lines, long long matchId) {
    long long acc = matchId;
    vector<Range> possibleRanges = {{matchId, matchId}};

    for(auto it = lines.rbegin(); it != lines.rend(); ++it) {
        vector<Range> prevRanges;
        vector<string> equation = getEquation(*it);
        bool hasCondition = equation.size() == 7;
        for(auto range: possibleRanges) {
            
            if(hasCondition) {
                auto temp = range;
                if(clipRangeToCondition(temp, equation, false)) {
                    prevRanges.push_back(temp);
                }
            }

            auto a = invertAccumulator(equation, range.first);
            auto b = invertAccumulator(equation, range.second);
            Range inverted = {min(a,b), max(a,b)};

            if(!hasCondition || clipRangeToCondition(inverted, equation, true)) {
                prevRanges.push_back(inverted);
            }
        }
        mergeRanges(prevRanges);
        possibleRanges.swap(prevRanges);
    }
    // printRanges(possibleRanges);
    long long count = 0;
    for(auto range: possibleRanges) {
        count += range.second - range.first + 1;
    }
    return count;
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
    // Expected output: 207873533846238

    return 0;
}