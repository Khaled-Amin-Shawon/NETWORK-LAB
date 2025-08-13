#include <iostream>
#include <vector>
#include <string>
using namespace std;

// Bit Stuffing
string bitStuff(const string &data) {
    int count = 0;
    string stuffed;
    for (char bit : data) {
        stuffed += bit;
        if (bit == '1') {
            count++;
            if (count == 5) {
                stuffed += '0';
                count = 0;
            }
        } else {
            count = 0;
        }
    }
    return stuffed;
}

string bitUnstuff(const string &data) {
    int count = 0;
    string unstuffed;
    for (size_t i = 0; i < data.size(); i++) {
        unstuffed += data[i];
        if (data[i] == '1') {
            count++;
            if (count == 5 && i + 1 < data.size()) {
                i++; // skip stuffed 0
                count = 0;
            }
        } else {
            count = 0;
        }
    }
    return unstuffed;
}

// Byte Stuffing
vector<char> byteStuff(const vector<char> &data, char FLAG = 'F', char ESC = 'E') {
    vector<char> stuffed;
    for (char byte : data) {
        if (byte == FLAG || byte == ESC) {
            stuffed.push_back(ESC);
        }
        stuffed.push_back(byte);
    }
    return stuffed;
}

vector<char> byteUnstuff(const vector<char> &data, char FLAG = 'F', char ESC = 'E') {
    vector<char> unstuffed;
    bool skip = false;
    for (size_t i = 0; i < data.size(); i++) {
        if (skip) {
            unstuffed.push_back(data[i]);
            skip = false;
        } else if (data[i] == ESC) {
            skip = true;
        } else {
            unstuffed.push_back(data[i]);
        }
    }
    return unstuffed;
}

// Helper function to print vector<char>
void printVector(const vector<char> &v) {
    for (char c : v) cout << c << " ";
    cout << endl;
}

int main() {
    // Bit Stuffing Test
    string bitData = "011111101111110";
    string stuffedBits = bitStuff(bitData);
    string unstuffedBits = bitUnstuff(stuffedBits);

    cout << "Bit Stuffing:" << endl;
    cout << "Original : " << bitData << endl;
    cout << "Stuffed  : " << stuffedBits << endl;
    cout << "Unstuffed: " << unstuffedBits << endl << endl;

    // Byte Stuffing Test
    vector<char> byteData = {'A', 'B', 'F', 'C', 'E', 'D'};
    vector<char> stuffedBytes = byteStuff(byteData);
    vector<char> unstuffedBytes = byteUnstuff(stuffedBytes);

    cout << "Byte Stuffing:" << endl;
    cout << "Original : "; printVector(byteData);
    cout << "Stuffed  : "; printVector(stuffedBytes);
    cout << "Unstuffed: "; printVector(unstuffedBytes);

    return 0;
}
