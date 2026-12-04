#include <iostream>
#include "smartretail.h"

// Print the main menu, then the prompt "> "
void showMenu(const string& storeId) {
    cout << endl;
    cout << "RETAIL STAFF ASSISTANT - " << storeId << endl;
    cout << "--------------------------------" << endl;
    cout << "1. Search Product" << endl;
    cout << "2. Check Inventory" << endl;
    cout << "3. Check Promotion" << endl;
    cout << "4. Checkout Calculator" << endl;
    cout << "5. Feedback Summary (extension)" << endl;
    cout << "6. Recommend Product (extension)" << endl;
    cout << "0. Exit" << endl;
    cout << "> ";
}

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

    // 3. Sort products by product_id once, so findProduct can use binary search
    sortProducts(products);

    // 4. Show what was loaded
    cout << "Loaded " << products.size() << " products, "
         << inventory.size() << " inventory lines, "
         << promotions.size() << " promotions." << endl;

    // 5. Menu loop: show menu, read choice, run the matching function
    bool running = true;
    while (running) {
        showMenu(storeId);

        string line;
        // end of input (EOF): exit cleanly instead of looping forever
        if (!getline(cin, line)) {
            cout << endl;
            break;
        }

        // letters or empty input are not a valid option
        int choice = -1;
        if (!toInt(line, choice)) {
            cout << "Invalid option: '" << line << "'" << endl;
            continue;
        }

        switch (choice) {
            case 1:
                searchProduct(products, inventory, promotions, storeId);
                break;
            case 2:
                checkInventory(products, inventory, storeId);
                break;
            case 3:
                checkPromotion(products, promotions);
                break;
            case 4:
                // inventory is passed by reference so stock can be deducted
                checkout(products, inventory, promotions, storeId);
                break;
            case 5:
            case 6:
                cout << "This extension is not implemented." << endl;
                break;
            case 0:
                running = false;
                break;
            default:
                cout << "Invalid option: '" << line << "'" << endl;
                break;
        }
    }

    cout << "Goodbye." << endl;
    return 0;
}
