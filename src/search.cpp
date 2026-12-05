#include "smartretail.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

namespace {

string trimCr(const string& s) {
    if (!s.empty() && s.back() == '\r') {
        return s.substr(0, s.size() - 1);
    }
    return s;
}

bool containsIgnoreCase(const string& hay, const string& needleLower) {
    if (needleLower.empty()) {
        return true;
    }
    string hayLower = toLower(hay);
    return hayLower.find(needleLower) != string::npos;
}

}  // namespace

void searchProduct(const vector<Product>& products,
                   const vector<Inventory>& inventory,
                   const vector<Promotion>& promotions, const string& storeId) {
    string query;
    cout << "Product ID or keyword: ";
    if (!getline(cin, query)) {
        cout << "\n";
        return;
    }
    query = trimCr(query);

    string lowerQuery = toLower(query);
    if (lowerQuery.empty()) {
        cout << "No matching products found.\n";
        return;
    }

    vector<int> matchedIndices;
    for (size_t i = 0; i < products.size(); ++i) {
        string lowerId = toLower(products[i].productId);
        if (lowerId == lowerQuery || containsIgnoreCase(products[i].name, lowerQuery)) {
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
            cout << p.productId << " - " << p.name << " - " << formatMoney(p.price) << " VND\n";
        }
        return;
    }

    const Product& p = products[matchedIndices[0]];
    int stock = getStock(inventory, storeId, p.productId);
    string status = stockStatus(stock);
    int promoIdx = bestPromotion(promotions, p.productId, 1);
    int discount = (promoIdx != -1) ? promotions[promoIdx].discountPercent : 0;
    long long finalAmt = finalPrice(p.price, 1, discount);

    cout << "Product: " << p.name << " (" << p.productId << ")\n";
    cout << "Category: " << p.category << " | Brand: " << p.brand << " | Rating: " << p.rating << "\n";
    cout << "Price: " << formatMoney(p.price) << " VND\n";
    cout << "Stock: " << stock << " - " << status << "\n";
    if (promoIdx != -1) {
        cout << "Promotion: " << promotions[promoIdx].promoId << " - "
             << promotions[promoIdx].discountPercent << "% OFF\n";
    } else {
        cout << "Promotion: None\n";
    }
    cout << "Final price: " << formatMoney(finalAmt) << " VND\n";
}
