#include "smartretail.h"
#include <iostream>
#include <string>
#include <vector>

static string readLineTrimCr() {
    string line;
    if (!getline(cin, line)) {
        return "";
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    return line;
}

static bool isProductMatch(const Product& p, const string& lowerQuery) {
    return toLower(p.productId) == lowerQuery ||
           toLower(p.name).find(lowerQuery) != string::npos;
}

void searchProduct(const vector<Product>& products,
                   const vector<Inventory>& inventory,
                   const vector<Promotion>& promotions, const string& storeId) {
    cout << "Product ID or keyword: ";
    string query = readLineTrimCr();
    if (cin.eof() && query.empty()) {
        return;
    }

    string lowerQuery = toLower(query);
    vector<int> matchedIndices;
    for (size_t i = 0; i < products.size(); ++i) {
        if (!lowerQuery.empty() && isProductMatch(products[i], lowerQuery)) {
            matchedIndices.push_back(static_cast<int>(i));
        }
    }

    if (matchedIndices.empty()) {
        cout << "No matching products found.\n";
        return;
    }

    if (matchedIndices.size() > 1) {
        for (size_t i = 0; i < matchedIndices.size(); ++i) {
            const Product& p = products[matchedIndices[i]];
            cout << p.productId << " - " << p.name << " - "
                 << formatMoney(p.price) << " VND\n";
        }
        return;
    }

    const Product& p = products[matchedIndices[0]];
    int stock = getStock(inventory, storeId, p.productId);
    int promoIdx = bestPromotion(promotions, p.productId, 1);
    int discount = (promoIdx != -1) ? promotions[promoIdx].discountPercent : 0;
    long long priceAfterPromo = finalPrice(p.price, 1, discount);

    cout << "Product: " << p.name << " (" << p.productId << ")\n";
    cout << "Category: " << p.category << " | Brand: " << p.brand
         << " | Rating: " << p.rating << "\n";
    cout << "Price: " << formatMoney(p.price) << " VND\n";
    cout << "Stock: " << stock << " " << stockStatus(stock) << "\n";
    if (promoIdx != -1) {
        cout << "Promotion: " << promotions[promoIdx].promoId << " "
             << promotions[promoIdx].discountPercent << "% OFF\n";
    } else {
        cout << "Promotion: None\n";
    }
    cout << "Final price: " << formatMoney(priceAfterPromo) << " VND\n";
}