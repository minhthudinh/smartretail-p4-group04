#include <iostream>
#include "smartretail.h"

int main(int argc, char* argv[]) {
    // 1. Read command-line arguments: p4 <data_folder> [store_id]
    if (argc < 2) {
        cerr << "Usage: p4 <data_folder> [store_id]" << endl;
        return 1;
    }
    string folder = argv[1];
    string storeId = "S001";
    if (argc >= 3) storeId = argv[2];

    // 2. Load the three CSV files into vectors of structs
    vector<Product> products;
    vector<Inventory> inventory;
    vector<Promotion> promotions;

    if (!loadProducts(folder, products)) return 1;
    if (!loadInventory(folder, inventory)) return 1;
    // promotions need the product list to skip unknown product ids
    if (!loadPromotions(folder, products, promotions)) return 1;

    // 3. Show what was loaded
    cout << "RETAIL STAFF ASSISTANT - " << storeId << endl;
    cout << "Loaded " << products.size() << " products, "
         << inventory.size() << " inventory lines, "
         << promotions.size() << " promotions." << endl;
    return 0;
}
