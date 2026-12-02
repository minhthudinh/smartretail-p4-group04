# T03 – Program entry: main() loads the data (Thư)

Code: `src/main.cpp`. The menu loop and `showMenu()` are added in M3, when keys 1–4 are ready.

![main flowchart](T03-main.drawio.png)

## Pseudocode

```
FUNCTION main(argc, argv)
    IF argc < 2 THEN
        PRINT "Usage: p4 <data_folder> [store_id]" to cerr
        RETURN 1
    END IF
    folder ← argv[1]
    storeId ← "S001"                         // default store
    IF argc >= 3 THEN
        storeId ← argv[2]
    END IF

    products ← empty list, inventory ← empty list, promotions ← empty list
    IF NOT loadProducts(folder, products) THEN RETURN 1        // error already printed
    IF NOT loadInventory(folder, inventory) THEN RETURN 1
    IF NOT loadPromotions(folder, products, promotions) THEN RETURN 1
                                             // promotions need products to skip unknown ids

    PRINT "RETAIL STAFF ASSISTANT - " + storeId
    PRINT number of products, inventory lines and promotions loaded
    RETURN 0
END FUNCTION
```
