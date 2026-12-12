#include <iostream>
#include <fstream>

#include "conversion.hpp"

int Converter::str2Int(string str) {
    try {
        return stoi(str);
    } catch (const invalid_argument& e) {
        cerr << "Invalid argument: " << e.what() << endl;
        return 0;
    } catch (const out_of_range& e) {
        cerr << "Out of range: " << e.what() << endl;
        return 0;
    }
}

double Converter::str2Double(string str) {
    try {
        return stod(str);
    } catch (const invalid_argument& e) {
        cerr << "Invalid argument: " << e.what() << endl;
        return 0.0;
    } catch (const out_of_range& e) {
        cerr << "Out of range: " << e.what() << endl;
        return 0.0;
    }
}

float Converter::str2Float(string str) {
    try {
        return stof(str);
    } catch (const invalid_argument& e) {
        cerr << "Invalid argument: " << e.what() << endl;
        return 0.0f;
    } catch (const out_of_range& e) {
        cerr << "Out of range: " << e.what() << endl;
        return 0.0f;
    }
}

long Converter::str2Long(string str) {
    try {
        return stol(str);
    } catch (const invalid_argument& e) {
        cerr << "Invalid argument: " << e.what() << endl;
        return 0;
    } catch (const out_of_range& e) {
        cerr << "Out of range: " << e.what() << endl;
        return 0;
    }
}

long long Converter::str2LL(string str) {
    try {
        return stoll(str);
    } catch (const invalid_argument& e) {
        cerr << "Invalid argument: " << e.what() << endl;
        return 0;
    } catch (const out_of_range& e) {
        cerr << "Out of range: " << e.what() << endl;
        return 0;
    }
}