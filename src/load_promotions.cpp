#include "smartretail.h"
#include <fstream>
#include <iostream>

// Kiểm tra product_id có trong danh sách sản phẩm hay không (duyệt tuần tự)
static bool productExists(const vector<Product>& products, const string& productId) {
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].productId == productId) {
            return true;
        }
    }
    return false;
}

bool loadPromotions(const string& folder, const vector<Product>& products,
                    vector<Promotion>& promotions) {
    string path = folder + "/promotions.csv";
    ifstream file(path);
    if (!file.is_open()) {
        cerr << "Error: cannot open " << path << endl;
        return false;
    }

    string line;
    getline(file, line);              // bỏ dòng header (dòng 1)
    int lineNumber = 1;

    while (getline(file, line)) {
        lineNumber++;
        if (line.empty() || line == "\r") {
            continue;                 // bỏ dòng trống
        }

        vector<string> fields = splitLine(line, ',');

        // 1. Đủ 4 cột
        if (fields.size() != 4) {
            cerr << "Warning: promotions.csv line " << lineNumber
                 << " skipped (expected 4 fields)" << endl;
            continue;
        }

        // 2. product_id có trong products
        if (!productExists(products, fields[1])) {
            cerr << "Warning: promotions.csv line " << lineNumber
                 << " skipped (unknown product " << fields[1] << ")" << endl;
            continue;
        }

        // 3. discount_percent là số
        int discount = 0;
        if (!toInt(fields[2], discount)) {
            cerr << "Warning: promotions.csv line " << lineNumber
                 << " skipped (discount is not a number)" << endl;
            continue;
        }

        // 4. discount_percent từ 0 đến 100
        if (discount < 0 || discount > 100) {
            cerr << "Warning: promotions.csv line " << lineNumber
                 << " skipped (discount out of range 0-100)" << endl;
            continue;
        }

        // 5. min_quantity là số và >= 1
        int minQuantity = 0;
        if (!toInt(fields[3], minQuantity) || minQuantity < 1) {
            cerr << "Warning: promotions.csv line " << lineNumber
                 << " skipped (invalid min_quantity)" << endl;
            continue;
        }

        // Dòng hợp lệ -> thêm vào vector
        Promotion p;
        p.promoId = fields[0];
        p.productId = fields[1];
        p.discountPercent = discount;
        p.minQuantity = minQuantity;
        promotions.push_back(p);
    }

    file.close();
    return true;
}
