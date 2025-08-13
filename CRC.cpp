#include <iostream>
#include <string>
using namespace std;

// XOR operation between two binary strings
string xorOperation(string a, string b) {
    string result = "";
    for (int i = 1; i < b.length(); i++) {
        result += (a[i] == b[i]) ? '0' : '1';
    }
    return result;
}

// CRC division function
string crcDivision(string dividend, string divisor) {
    int pick = divisor.length();
    string temp = dividend.substr(0, pick);
    int n = dividend.length();

    while (pick < n) {
        if (temp[0] == '1')
            temp = xorOperation(divisor, temp) + dividend[pick];
        else
            temp = xorOperation(string(pick, '0'), temp) + dividend[pick];
        pick++;
    }

    // Last step
    if (temp[0] == '1')
        temp = xorOperation(divisor, temp);
    else
        temp = xorOperation(string(pick, '0'), temp);

    return temp;
}

int main() {
    string data = "1101011011";     // Sender's data
    string generator = "10011";     // CRC generator polynomial

    // Sender Side
    string appendedData = data + string(generator.length() - 1, '0');
    string remainder = crcDivision(appendedData, generator);
    string codeword = data + remainder;

    cout << "=== Sender Side ===" << endl;
    cout << "Data:      " << data << endl;
    cout << "Generator: " << generator << endl;
    cout << "Remainder: " << remainder << endl;
    cout << "Codeword:  " << codeword << endl << endl;

    // Receiver Side
    cout << "=== Receiver Side ===" << endl;
    string receivedCodeword = codeword;  // Assume correct reception
    // To simulate error, uncomment the next line:
    // receivedCodeword[3] = (receivedCodeword[3] == '0') ? '1' : '0';

    string check = crcDivision(receivedCodeword, generator);

    if (check.find('1') == string::npos) {
        cout << "No Error Detected" << endl;
    } else {
        cout << "Error Detected!" << endl;
    }

    return 0;
}
