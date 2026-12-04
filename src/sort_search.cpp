#include "smartretail.h"

// Sort products by productId in ascending order (selection sort)
void sortProducts(vector<Product>& products) {
    int n = (int)products.size();
    for (int i = 0; i < n - 1; i++) {                          // step 1
        int minIndex = i;                                      // step 2
        for (int j = i + 1; j < n; j++) {                      // step 3
            if (products[j].productId < products[minIndex].productId) {
                minIndex = j;                                  // step 4
            }
        }
        if (minIndex != i) {                                   // step 5: swap
            Product temp = products[i];
            products[i] = products[minIndex];
            products[minIndex] = temp;
        }
    }
}

// Recursive binary search on products sorted by productId.
// Returns the index of the product, or -1 if not found.
int findProduct(const vector<Product>& products, const string& productId, int low, int high) {
    if (low > high) {                                          // step 1: not found
        return -1;
    }
    int mid = (low + high) / 2;                                // step 2
    if (products[mid].productId == productId) {                // step 3: found
        return mid;
    }
    if (productId < products[mid].productId) {                 // step 4: left half
        return findProduct(products, productId, low, mid - 1);
    }
    return findProduct(products, productId, mid + 1, high);    // step 5: right half
}
