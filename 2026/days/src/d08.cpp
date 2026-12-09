#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdint>

#include "input.hpp"
#include "conversion.hpp"
#include "logger.hpp"

using namespace std;

string reverseStr(string str) {
    if(str.empty()) {
        return str;
    }
    string revStr = str;
    std::reverse(revStr.begin(), revStr.end());
    return revStr; 
}

int64_t lengthAtIdx(int64_t n, string seed) {
    return seed.length() + ( n * ( n + 1 )) / 2;
}

int64_t getStoredChunkIdx(int64_t idx, vector<int64_t> startIdxs) {
    int64_t low = 0;
    int64_t high = startIdxs.size();

    while(low < high) {
        int64_t middle = floor((low+high)/2);
        if(startIdxs[middle] <= idx) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low - 1;
}

string getRange(vector<string> chunks, vector<int64_t> startIdxs, int64_t start, int64_t count) {
    string rangeStr = "";
    int64_t idx = start;
    int64_t remaining = count;
    while(remaining > 0) {
        auto i = getStoredChunkIdx(idx, startIdxs);
        auto localIdx = idx - startIdxs[i];

        int64_t available = chunks[i].length() - localIdx;
        auto take = min(remaining, available);

        for(int j = localIdx; j < localIdx + take; j++) {
            rangeStr += chunks[i][j];
        }
        idx += take;
        remaining -= take;
    }
    return rangeStr;
}

char getChar(vector<string> chunks, vector<int64_t> startIdxs, int64_t idx) {
    auto i = getStoredChunkIdx(idx, startIdxs);
    int16_t localIdx = idx - startIdxs[i];
    return chunks[i].at(localIdx);
}

int64_t getChunkIdx(int64_t targetIdx, string seed) {
    int64_t low = 0;
    int64_t high = seed.length();

    if(targetIdx < seed.length()) {
        return 0;
    }

    while(lengthAtIdx(high, seed) <= targetIdx) {
        high *= 2;
    }
    while(low < high) {
        int64_t middle = low + ( high - low ) / 2;
        if(lengthAtIdx(middle, seed) <= targetIdx) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return low;
}

string  part_a(vector<string> lines) {
    string seed = Input::parseLineWithDelimiter(lines[0], ": ")[1];
    int passStart = Converter::str2Int(Input::parseLineWithDelimiter(lines[1], ": ")[1])-1;
    int passSize = Converter::str2Int(Input::parseLineWithDelimiter(lines[2], ": ")[1]);

    int reqLength = passStart + passSize;
    int rIdx = 0;
    int reverseLen = 1;
    while(seed.length() < reqLength){
        string s = reverseStr(seed.substr(rIdx, reverseLen));
        seed += s;
        rIdx++;
        reverseLen++;
    }
    return seed.substr(passStart, passSize);
}

string part_b (vector<string> lines) {
    string seed = Input::parseLineWithDelimiter(lines[0], ": ")[1];
    int64_t passStart = Converter::str2Long(Input::parseLineWithDelimiter(lines[1], ": ")[1])-1;
    passStart += 100000000000000; //15 digits
    int passSize = Converter::str2Long(Input::parseLineWithDelimiter(lines[2], ": ")[1]);

    auto lastChunk = getChunkIdx(passStart + passSize-1, seed);
    int64_t neededPrefixLength = 2 * lastChunk - 1;

    vector<string> pieces = {seed};
    vector<int64_t> pieceStarts = {0};
    int storedSize = seed.length();

    int64_t n = 1;
    while(storedSize < neededPrefixLength){
        string source = getRange(pieces, pieceStarts, n-1, n);
        auto chunk = reverseStr(source);
        pieceStarts.push_back(storedSize);
        pieces.push_back(chunk);
        storedSize += chunk.length();
        n++;
    }

    int64_t endIdx = passStart + passSize;
    string password = "";
    for(int64_t k = passStart; k < endIdx; k++) {
        if(k < seed.size()) {
            password += seed[k];
            continue;
        }

        n = getChunkIdx(k, seed);
        auto offset = k - lengthAtIdx(n-1, seed);
        auto sourceIdx = 2 * n - 2 - offset;
        password += getChar(pieces, pieceStarts, sourceIdx);
    }
    return password;
}

int main() {
    Logger::printTitle("Day 8: Word Pass");

    // Part A
    vector<string> lines = Input::getLines(".\\data\\08.txt");
    auto resulta =  part_a(lines);
    cout << "Part A Output: " << resulta << endl;
    // Expected output: pbbkcsppkvwspbtv

    // Part B
    lines = Input::getLines(".\\data\\08.txt");
    auto resultb = part_b(lines);
    cout << "Part B Output: " << resultb << endl;
    // Expected output: kpsctvwsckbtvwps

    return 0;
}