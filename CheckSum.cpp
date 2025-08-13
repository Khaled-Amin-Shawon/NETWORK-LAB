#include <bits/stdc++.h>
using namespace std;

// Function to add two binary strings with carry wrap-around
string addBinary(string a, string b) {
    int n = a.size();
    int carry = 0;
    string result(n, '0');

    for (int i = n - 1; i >= 0; i--) {
        int sum = (a[i] - '0') + (b[i] - '0') + carry;
        result[i] = (sum % 2) + '0';
        carry = sum / 2;
    }

    // Wrap-around carry
    while (carry) {
        for (int i = n - 1; i >= 0 && carry; i--) {
            int sum = (result[i] - '0') + carry;
            result[i] = (sum % 2) + '0';
            carry = sum / 2;
        }
    }
    return result;
}

// Function to get 1's complement
string onesComplement(string s) {
    for (char &c : s) c = (c == '0') ? '1' : '0';
    return s;
}

int main() {
    vector<string> data = {"10011001", "11100011", "00111101"};
    string sum = data[0];

    // Add all data blocks
    for (int i = 1; i < data.size(); i++) {
        sum = addBinary(sum, data[i]);
    }

    // Get checksum
    string checksum = onesComplement(sum);
    cout << "Checksum: " << checksum << endl;

    // Encoding: append checksum
    vector<string> transmitted = data;
    transmitted.push_back(checksum);

    // Decoding: receiver adds everything
    string receiverSum = transmitted[0];
    for (int i = 1; i < transmitted.size(); i++) {
        receiverSum = addBinary(receiverSum, transmitted[i]);
    }

    // Check for error
    if (receiverSum.find('0') == string::npos)
        cout << "No Error Detected" << endl;
    else
        cout << "Error Detected" << endl;

    return 0;
}
