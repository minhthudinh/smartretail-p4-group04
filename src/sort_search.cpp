#include "smartretail.h"

// Sort products by productId in ascending order using selection sort
void sortProducts(vector<Product>& products) {
    int n = static_cast<int>(products.size());
    for (int i = 0; i < n - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < n; j++) {
            if (products[j].productId < products[minIndex].productId) {
                minIndex = j;
            }
        }
        if (minIndex != i) {
            Product temp = products[i];
            products[i] = products[minIndex];
            products[minIndex] = temp;
        }
    }
}

// Recursive binary search on products sorted by productId
// Returns the index of the product, or -1 if not found
int findProduct(const vector<Product>& products, const string& productId, int low, int high) {
    if (low > high) {
        return -1;
    }

    int mid = low + (high - low) / 2;

    if (products[mid].productId == productId) {
        return mid;
    }

    if (productId < products[mid].productId) {
        return findProduct(products, productId, low, mid - 1);
    }

    return findProduct(products, productId, mid + 1, high);
}
