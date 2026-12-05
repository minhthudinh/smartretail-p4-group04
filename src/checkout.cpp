#include "smartretail.h"
#include <cctype>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

static string trimCr(const string& s) {
    if (!s.empty() && s.back() == '\r') {
        return s.substr(0, s.size() - 1);
    }
    return s;
}

static string trimSpaces(const string& s) {
    size_t start = 0;
    while (start < s.size() && isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

static int resolveProductIndex(const vector<Product>& products, const string& productId) {
    if (products.empty()) {
        return -1;
    }
    // Try recursive binary search (T10) first; fallback to linear scan if unsorted
    int idx = findProduct(products, productId, 0, static_cast<int>(products.size()) - 1);
    if (idx != -1) {
        return idx;
    }
    for (size_t i = 0; i < products.size(); ++i) {
        if (products[i].productId == productId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

static int findInventoryIndex(const vector<Inventory>& inventory, const string& storeId,
                              const string& productId) {
    for (size_t i = 0; i < inventory.size(); ++i) {
        if (inventory[i].storeId == storeId && inventory[i].productId == productId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

struct CartItem {
    int productIdx;
    int quantity;
    int promoIdx;
    long long lineTotal;
};

bool confirm(const string& question) {
    string line;
    while (true) {
        cout << question << ": ";
        if (!getline(cin, line)) {
            return false;
        }
        line = trimSpaces(trimCr(line));
        if (line.size() == 1) {
            char ch = static_cast<char>(tolower(static_cast<unsigned char>(line[0])));
            if (ch == 'y') {
                return true;
            }
            if (ch == 'n') {
                return false;
            }
        }
        cout << "Please enter y or n.\n";
    }
}

void checkout(const vector<Product>& products, vector<Inventory>& inventory,
              const vector<Promotion>& promotions, const string& storeId) {
    vector<CartItem> cart;
    string line;

    while (true) {
        cout << "Product ID (Enter to finish): ";
        if (!getline(cin, line)) {
            cout << "\n";
            return;
        }
        string productId = trimSpaces(trimCr(line));
        if (productId.empty()) {
            break;
        }

        int pIdx = resolveProductIndex(products, productId);
        if (pIdx == -1) {
            cout << "Product '" << productId << "' not found.\n";
            continue;
        }

        cout << "Quantity: ";
        if (!getline(cin, line)) {
            cout << "\n";
            return;
        }
        string qtyStr = trimSpaces(trimCr(line));
        int qty = 0;
        if (!toInt(qtyStr, qty) || qty <= 0) {
            cout << "Rejected: invalid quantity.\n";
            continue;
        }

        int currentStock = getStock(inventory, storeId, products[pIdx].productId);
        int alreadyInCart = 0;
        int existingCartPos = -1;
        for (size_t i = 0; i < cart.size(); ++i) {
            if (cart[i].productIdx == pIdx) {
                alreadyInCart += cart[i].quantity;
                existingCartPos = static_cast<int>(i);
            }
        }

        if (alreadyInCart + qty > currentStock) {
            int remainingAvailable = currentStock - alreadyInCart;
            if (remainingAvailable < 0) {
                remainingAvailable = 0;
            }
            cout << "Rejected: only " << remainingAvailable << " more available.\n";
            continue;
        }

        int totalQtyForProduct = alreadyInCart + qty;
        int promoIdx = bestPromotion(promotions, products[pIdx].productId, totalQtyForProduct);
        int discount = (promoIdx != -1) ? promotions[promoIdx].discountPercent : 0;
        long long totalForProduct = finalPrice(products[pIdx].price, totalQtyForProduct, discount);

        if (existingCartPos != -1) {
            cart[existingCartPos].quantity = totalQtyForProduct;
            cart[existingCartPos].promoIdx = promoIdx;
            cart[existingCartPos].lineTotal = totalForProduct;
        } else {
            CartItem item;
            item.productIdx = pIdx;
            item.quantity = qty;
            item.promoIdx = promoIdx;
            item.lineTotal = totalForProduct;
            cart.push_back(item);
        }
    }

    if (cart.empty()) {
        cout << "Cart is empty.\n";
        return;
    }

    long long grandTotal = 0;
    cout << "CART\n";
    for (size_t i = 0; i < cart.size(); ++i) {
        const Product& prod = products[cart[i].productIdx];
        cout << prod.productId << " " << prod.name << " x" << cart[i].quantity << " -> "
             << formatMoney(cart[i].lineTotal) << " VND";
        if (cart[i].promoIdx != -1) {
            cout << " (" << promotions[cart[i].promoIdx].promoId << " -"
                 << promotions[cart[i].promoIdx].discountPercent << "%)";
        }
        cout << "\n";
        grandTotal += cart[i].lineTotal;
    }

    cout << "TOTAL: " << formatMoney(grandTotal) << " VND\n";
    cout << "Accepted payment: Cash | Card (at the POS terminal) | QR\n";

    if (!confirm("Confirm sale and deduct stock? (y/n)")) {
        cout << "Checkout cancelled. Stock unchanged.\n";
        return;
    }

    for (size_t i = 0; i < cart.size(); ++i) {
        const string& prodId = products[cart[i].productIdx].productId;
        int invIdx = findInventoryIndex(inventory, storeId, prodId);
        if (invIdx != -1) {
            inventory[invIdx].stock -= cart[i].quantity;
            if (inventory[invIdx].stock < 0) {
                inventory[invIdx].stock = 0;
            }
        }
    }

    cout << "Stock deducted for " << cart.size() << " lines.\n";
}
