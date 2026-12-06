#include <iostream>
#include <map>
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <sstream>
#include <unordered_map>

#include "input.hpp"
#include "conversion.hpp"
#include "logger.hpp"

const char DIV = '/';
const char MULTI = '*';
const string REPLACE = "->";
const string OCT = "oct";
const string BKSP = "bksp";

using namespace std;

void printPermutations(map<int, vector<string>> perms) {
     for(auto const& pair: perms){
        cout << pair.first << " -> {";
        for(string button: pair.second) {
            cout << button << ", ";
        }
        cout << "}" << endl;
    }
}

void printPermutations(vector<vector<string>> perms) {
    for(vector<string> perm: perms) {
        cout << "{ ";
        for(string button: perm) {
            cout << button  << " ";
        }
        cout << "}" << endl;
    }
}

string replaceAll(string text, const string& from, const string& to) {
    if(from.empty()) {
        return text;
    }
    size_t pos = 0;
    while((pos = text.find(from, pos)) != string::npos) {
        text.replace(pos, from.length(), to);
        pos += to.length();
    }
    return text;
}

string updateMicrowaveValue(string input, string displayVal) {
    string trimmedInput = input.substr(1, input.size()-2);
    //cout << trimmedInput << endl;

    int displayInt = !displayVal.empty() ? Converter::str2Int(displayVal) : 0;
    if(trimmedInput.find(MULTI) != string::npos) {
        if(displayVal.empty()) {
            return displayVal;
        }   
        displayInt *= Converter::str2Int(trimmedInput.substr(1, trimmedInput.size()-1));
        return std::to_string(displayInt);
    } else if(trimmedInput.find(DIV) != string::npos) {
        if(displayVal.empty()) {
            return displayVal;
        } 
        //cout << trimmedInput.substr(1, trimmedInput.size()-1) << endl;
        displayInt /= Converter::str2Int(trimmedInput.substr(1, trimmedInput.size()-1));
        return std::to_string(displayInt);
    } else if(trimmedInput.find(REPLACE) != string::npos) {
        if(displayVal.empty()) {
            displayVal = "0";
        }
        trimmedInput = replaceAll(trimmedInput.c_str(), "->", " ");
        vector<string> inputVals = Input::parseLineWithDelimiter(trimmedInput, " ");
        displayVal = replaceAll(displayVal.c_str(), inputVals[0].c_str(), inputVals[1].c_str());
        return displayVal;
    } else if(trimmedInput.find(OCT) != string::npos) {
        if(displayVal.empty()) {
            displayVal = "0";
        } 
        std::ostringstream out;
        out << oct << displayInt;
        return out.str();
    } else if(trimmedInput.find(BKSP) != string::npos) {
        if(!displayVal.empty() && displayVal != "0") {
           displayVal.erase(displayVal.size()-1, 1);
        }
        return displayVal; 
    } else {
        displayVal += trimmedInput;
        return displayVal;
    }
}

int part_a(vector<string> buttons) {
    map<int, vector<string>> permutations;
    for(string button: buttons) {
        string displayVal = updateMicrowaveValue(button, "");
        int displayInt = !displayVal.empty() ? Converter::str2Int(displayVal) : 0;
        if(permutations.find(displayInt) == permutations.end()) {
            permutations[displayInt] = {button};
            // Logger::printVector(permutations[displayInt]);
            // cout << "resolves to  " << displayInt << endl;
        }
    }
    // cout << "Permutations: " << permutations.size() << endl;

    for(int i = 0; i < buttons.size(); i++) {
        string displayVal = updateMicrowaveValue(buttons[i], "");
        for(int j = i; j < buttons.size(); j++) {
            string displayVal2 = updateMicrowaveValue(buttons[j], displayVal);
            int displayInt = !displayVal.empty() ? Converter::str2Int(displayVal2) : 0;
            if(permutations.find(displayInt) == permutations.end()) {
                permutations[displayInt] = {buttons[i], buttons[j]};
                // Logger::printVector(permutations[displayInt]);
                // cout << "resolves to  " << displayInt << endl;
            } 
        }
    }

    // cout << "Permutations: " << permutations.size() << endl;

    for(int i = 0; i < buttons.size(); i++) {
        string displayVal = updateMicrowaveValue(buttons[i], "");
        for(int j = 0; j < buttons.size(); j++) {
            string displayVal2 = updateMicrowaveValue(buttons[j], displayVal);
            for(int k = 0; k < buttons.size(); k++) {
                string displayVal3 = updateMicrowaveValue(buttons[k], displayVal2);
                int displayInt = !displayVal.empty() ? Converter::str2Int(displayVal3) : 0;
                //Logger::printVector({buttons[i], buttons[j], buttons[k]});
                // cout << "with diplay int " << displayInt << endl;
                if(permutations.find(displayInt) == permutations.end()) {
                    permutations[displayInt] = {buttons[i], buttons[j], buttons[k]};
                    // Logger::printVector(permutations[displayInt]);
                    // cout << "resolves to  " << displayInt << endl;
                } 
            } 
        }
    }

    // cout << "Permutations: " << permutations.size() << endl;
    printPermutations(permutations);

    int reachableValSum = 0;
    for(auto const& pair: permutations) {
        reachableValSum += pair.first;
    }
    return reachableValSum;
}

// vector<vector<string>> getKPermuatations(vector<string> buttons, int k) {
//      vector<vector<string>> permutations;

//     if (k < 0 || (k > 0 && buttons.empty())) return permutations;

//     vector<string> current;

//     auto generate = [&](auto&& self) -> void {
//         if (static_cast<int>(current.size()) == k) {
//             permutations.push_back(current);
//             return;
//         }

//         for (const auto& b : buttons) {
//             current.push_back(b);
//             self(self);
//             current.pop_back();
//         }
//     };

//     generate(generate);
//     return permutations;
// }

// long part_b (vector<string> buttons) {
//     unordered_set<long> displayInts;
//     // vector<bool> visited(10000, false);
//     // vector<vector<string>> permutations;
//     bool hasNewPermutations = true;

//     // bool all_true = std::all_of(std::next(visited.begin()), visited.end(),
//     //     [&](const auto& x) {return x == true; });

//     long k = 1;
//     do {
//         vector<vector<string>> newPerms;
//         if(k==1L) {
//             for(string button: buttons) {
//                 newPerms.push_back({button});
//             }
//         } else {
//             newPerms = getKPermuatations(buttons, k);
//         }
//         k++;

//         // printPermutations(newPerms);
//         cout << "Found " << newPerms.size() << " permutations" << endl;
//         hasNewPermutations = false;
//         for(vector<string> perm : newPerms) {
//             string displayVal = "";
//             // Logger::printVector(perm);
//             for(int i = 0; i < perm.size(); i++) {
//                 string nextDisplayVal = updateMicrowaveValue(perm[i], displayVal);
//                 // cout << nextDisplayVal << endl;
//                 if(nextDisplayVal.length() <= 4) {
//                     displayVal = nextDisplayVal;
//                     // cout << "Updated" << endl;
//                 }
//             }
//             long displayInt = !displayVal.empty() ? Converter::str2Long(displayVal) : 0;
//             // cout << (displayInts.find(displayInt) == displayInts.end()) << endl;
//             if(displayInts.find(displayInt) == displayInts.end()) {
//                 hasNewPermutations = true;
//                 displayInts.insert(displayInt);
//                 cout << displayInt << endl;
//             }
//         }
//         cout << "Has new permutations: " << hasNewPermutations << endl; 
//         // if (hasNewPermutations) {
//         //     permutations.
//         // }
//     } while(hasNewPermutations);

//     long reachableValSum = 0;
//     for(auto val: displayInts) {
//         // cout << val << endl;
//         reachableValSum += val;
//     }
//     return reachableValSum;
// }

int main() {
    Logger::printTitle("Day 5: Rhythmic Factory");

    // Part A
    vector<string> lines = Input::getLines(".\\data\\05.txt");
    vector<string> buttons = Input::parseLineWithDelimiter(lines[0], " ");
    int resulta =  part_a(buttons);
    cout << "Part A Output: " << resulta << endl;
    // Expected output: 19872

    // Part B
    // lines = Input::getLines(".\\data\\s05.txt");
    // buttons = Input::parseLineWithDelimiter(lines[0], " ");
    // int resultb = part_b(buttons);
    // cout << "Part B Output: " << resultb << endl;
    // Expected output: 
    // 

    return 0;
}