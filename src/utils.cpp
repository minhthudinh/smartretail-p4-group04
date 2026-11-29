#include "smartretail.h"

vector<string> splitLine(const string& line, char separator) {
    vector<string> result;
    string current = "";
    
    for (size_t i = 0; i < line.size(); i++) {
        char c = line[i];
        if (c == '\r') {
            continue;
        }
        if (c == separator) {
            result.push_back(current);
            current = "";
        } else {
            current += c;
        }
    }
    result.push_back(current);
    return result;
}

bool toInt(const string& text, int& value) {
    if (text.empty()) {
        return false;
    }

    size_t start = 0;
    bool isNegative = false;

    if (text[0] == '-') {
        isNegative = true;
        start = 1;
        if (text.size() == 1) {
            return false;
        }
    }

    if (text.size() - start > 9) {
        return false;
    }

    int temp = 0;
    for (size_t i = start; i < text.size(); i++) {
        char c = text[i];
        if (c < '0' || c > '9') {
            return false;
        }
        temp = temp * 10 + (c - '0');
    }

    if (isNegative) {
        value = -temp;
    } else {
        value = temp;
    }
    return true;
}

string toLower(const string& text) {
    string result = text;
    for (size_t i = 0; i < result.size(); i++) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] = result[i] + 32;
        }
    }
    return result;
}

string formatMoney(long long amount) {
    if (amount == 0) {
        return "0";
    }

    bool isNegative = false;
    if (amount < 0) {
        isNegative = true;
        amount = -amount;
    }

    string digits = "";
    while (amount > 0) {
        char digitChar = (amount % 10) + '0';
        digits = digitChar + digits;
        amount /= 10;
    }

    string result = "";
    int count = 0;
    for (int i = (int)digits.size() - 1; i >= 0; i--) {
        result = digits[i] + result;
        count++;
        if (count == 3 && i > 0) {
            result = "," + result;
            count = 0;
        }
    }

    if (isNegative) {
        result = "-" + result;
    }
    return result;
}