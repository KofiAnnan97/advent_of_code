#include <iostream>
#include <unordered_map>
#include <vector>
#include <algorithm>

#include "input.hpp"
#include "conversion.hpp"
#include "logger.hpp"

std::unordered_map<long, int> getCounts(vector<string> lines) {
    std::unordered_map<long, int> counts;
    for (auto line : lines) {
        long value = Converter::str2Long(line);
        if (counts.find(value) == counts.end()) {
            counts[value] = 0;
        }
        counts[value] = counts[value] + 1;
    }
    return counts;
}

long part_a(vector<string>& lines) {
    std::unordered_map<long, int> counts = getCounts(lines);
    std::vector<std::pair<long, int>> counts_vector(counts.begin(), counts.end());
    std::sort(counts_vector.begin(), counts_vector.end(), [](auto& a, auto& b) {
        return a.second > b.second;
    });
    return counts_vector[0].first * counts_vector[1].first * counts_vector[2].first;
}

long part_b(vector<string>& lines) {
    std::unordered_map<long, int> counts = getCounts(lines);
    std::vector<std::pair<long, int>> counts_vector(counts.begin(), counts.end());
    std::sort(counts_vector.begin(), counts_vector.end(), [](auto& a, auto& b) {
        return a.second < b.second;
    });
    return counts_vector[0].first * counts_vector[1].first * counts_vector[2].first;
}

int main() {
     Logger::printTitle("Day 1: Dusty Shed");

    // Part A
    vector<string> lines = Input::getLines(".\\data\\01.txt");
    long resulta =  part_a(lines);
    cout << "Part A Output: " << resulta << endl;
    // Expected output: 399060480

    // Part B
    lines = Input::getLines(".\\data\\01.txt");
    long resultb = part_b(lines);
    cout << "Part B Output: " << resultb << endl;
    // Expected output: 539944710

    return 0;
}