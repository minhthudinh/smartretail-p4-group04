#include "smartretail.h"
#include <iostream>

int getStock(const vector<Inventory>& inventory, const string& storeId,
             const string& productId) {
    for (size_t i = 0; i < inventory.size(); ++i) {
        if (inventory[i].storeId == storeId &&
            inventory[i].productId == productId) {
            return inventory[i].stock;
        }
    }
    return 0;
}

string stockStatus(int stock) {
    if (stock <= 0) return "OUT OF STOCK";
    if (stock <= 2) return "CRITICAL";
    if (stock <= 5) return "LOW STOCK";
    return "AVAILABLE";
}

void checkInventory(const vector<Product>& products,
                    const vector<Inventory>& inventory, const string& storeId) {
    cout << "Product ID: ";
    string productId;
    if (!getline(cin, productId)) return;
    if (!productId.empty() && productId.back() == '\r') {
        productId.pop_back();
    }

    int idx = -1;
    for (size_t i = 0; i < products.size(); ++i) {
        if (products[i].productId == productId) {
            idx = static_cast<int>(i);
            break;
        }
    }

    if (idx == -1) {
        cout << "Product '" << productId << "' not found.\n";
        return;
    }

    int stock = getStock(inventory, storeId, productId);
    cout << products[idx].productId << " " << products[idx].name
         << " at " << storeId << ": " << stock << " " << stockStatus(stock) << "\n";
}

void checkPromotion(const vector<Product>& products,
                    const vector<Promotion>& promotions) {
    cout << "Product ID: ";
    string productId;
    if (!getline(cin, productId)) return;
    if (!productId.empty() && productId.back() == '\r') {
        productId.pop_back();
    }

    int idx = -1;
    for (size_t i = 0; i < products.size(); ++i) {
        if (products[i].productId == productId) {
            idx = static_cast<int>(i);
            break;
        }
    }

    if (idx == -1) {
        cout << "Product '" << productId << "' not found.\n";
        return;
    }

    cout << "Promotions for " << products[idx].productId
         << " (" << products[idx].name << "):\n";

    int count = 0;
    for (size_t i = 0; i < promotions.size(); ++i) {
        if (promotions[i].productId == productId) {
            cout << "- " << promotions[i].promoId << ": "
                 << promotions[i].discountPercent << "% OFF (min qty: "
                 << promotions[i].minQuantity << ")\n";
            ++count;
        }
    }

    if (count == 0) {
        cout << "No promotions available for this product.\n";
    }
}