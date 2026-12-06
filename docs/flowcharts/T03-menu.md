# T03 - Menu loop (main.cpp)

![T03 menu flowchart](T03-menu.drawio.png)

## Pseudocode

```
showMenu(storeId):
    print "RETAIL STAFF ASSISTANT - " + storeId
    print options 1-6 and 0
    print "> "

main (after the 3 files are loaded):
    sortProducts(products)              // sort once so findProduct can use binary search
    print "Loaded ... products, ... inventory lines, ... promotions."
    running = true
    while running:
        showMenu(storeId)
        if cannot read a line (EOF):
            break                       // exit cleanly, no infinite loop
        if line is not an integer (toInt fails):
            print "Invalid option: '<line>'"
            continue
        switch choice:
            case 1: searchProduct(products, inventory, promotions, storeId)
            case 2: checkInventory(products, inventory, storeId)
            case 3: checkPromotion(products, promotions)
            case 4: checkout(products, inventory, promotions, storeId)
            case 5, 6: print "This extension is not implemented."
            case 0: running = false
            default: print "Invalid option: '<line>'"
    print "Goodbye."
    return 0
```
