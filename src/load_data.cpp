#include "smartretail.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

static void warn(const string& fileName, int lineNumber, const string& reason) {
    cerr << "Warning: " << fileName << " line " << lineNumber
         << " skipped (" << reason << ")" << endl;
}

static bool toRating(const string& text, double& value) {
    if (text.empty() || text[0] == '-') {                      // step 1
        return false;
    }

    size_t found = text.find('.');                             // step 2
    int dotPos = -1;                                           // -1 if none
    if (found != string::npos) {
        dotPos = (int)found;
    }

    int whole = 0;
    if (dotPos == -1) {                                        // step 3
        if (!toInt(text, whole)) {                             // step 4
            return false;
        }
        value = whole;                                         // step 5
        return true;
    }

    string wholeText = text.substr(0, (size_t)dotPos);         // step 6
    string fracText = text.substr((size_t)dotPos + 1);

    if (fracText.empty()) {                                    // step 7
        return false;
    }
    if (!toInt(wholeText, whole)) {                            // step 8
        return false;
    }

    double divisor = 1;                                        // step 9
    size_t i = 0;
    while (i < fracText.size()) {                              // step 10
        if (fracText[i] < '0' || fracText[i] > '9') {          // step 11
            return false;
        }
        divisor = divisor * 10;                                // step 12
        i++;
    }

    int frac = 0;
    if (!toInt(fracText, frac)) {                              // step 13
        return false;
    }

    value = whole + frac / divisor;                            // step 14
    return true;
}

bool loadProducts(const string& folder, vector<Product>& products) {
    string path = folder + "/products.csv";
    ifstream file(path);                                       // step 1
    if (!file.is_open()) {                                     // step 2
        cerr << "Error: cannot open " << path << endl;
        return false;
    }

    string line;
    getline(file, line);                                       // step 3: header
    int lineNumber = 1;

    while (getline(file, line)) {                              // step 4
        lineNumber++;                                          // step 5

        if (line.empty() || line == "\r") {                    // step 6: blank line
            continue;
        }

        vector<string> cols = splitLine(line, ',');            // step 7

        if (cols.size() != 6) {                                // step 8
            warn("products.csv", lineNumber, "expected 6 fields");
            continue;
        }

        if (cols[0].empty()) {                                 // step 9
            warn("products.csv", lineNumber, "empty product_id");
            continue;
        }

        int priceInt = 0;
        if (!toInt(cols[4], priceInt) || priceInt < 0) {       // step 10
            warn("products.csv", lineNumber, "invalid price");
            continue;
        }

        double rating = 0;
        if (!toRating(cols[5], rating)) {                      // step 11
            warn("products.csv", lineNumber, "invalid rating");
            continue;
        }

        Product product;                                       // step 12
        product.productId = cols[0];
        product.name = cols[1];
        product.category = cols[2];
        product.brand = cols[3];
        product.price = priceInt;
        product.rating = rating;
        products.push_back(product);
    }

    return true;
}

bool loadInventory(const string& folder, vector<Inventory>& inventory) {
    string path = folder + "/inventory.csv";
    ifstream file(path);                                       // step 1
    if (!file.is_open()) {                                     // step 2
        cerr << "Error: cannot open " << path << endl;
        return false;
    }

    string line;
    getline(file, line);                                       // step 3: header
    int lineNumber = 1;

    while (getline(file, line)) {                              // step 4
        lineNumber++;                                          // step 5

        if (line.empty() || line == "\r") {                    // step 6: blank line
            continue;
        }

        vector<string> cols = splitLine(line, ',');            // step 7

        if (cols.size() != 3) {                                // step 8
            warn("inventory.csv", lineNumber, "expected 3 fields");
            continue;
        }

        if (cols[0].empty() || cols[1].empty()) {              // step 9
            warn("inventory.csv", lineNumber, "empty store_id or product_id");
            continue;
        }

        int stock = 0;
        if (!toInt(cols[2], stock) || stock < 0) {             // step 10
            warn("inventory.csv", lineNumber, "invalid stock");
            continue;
        }

        Inventory item;                                        // step 11
        item.storeId = cols[0];
        item.productId = cols[1];
        item.stock = stock;
        inventory.push_back(item);
    }

    return true;
}
