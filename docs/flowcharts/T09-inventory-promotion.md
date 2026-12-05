# T09 — Inventory & Promotion Flowcharts (Pseudocode)

## 1. `getStock(inventory, storeId, productId)`
```text
FUNCTION getStock(inventory, storeId, productId)
    FOR i FROM 0 TO inventory.size() - 1 DO
        IF inventory[i].storeId == storeId AND inventory[i].productId == productId THEN
            RETURN inventory[i].stock
        END IF
    END FOR
    RETURN 0
END FUNCTION
```

## 2. `stockStatus(stock)`
```text
FUNCTION stockStatus(stock)
    IF stock <= 0 THEN
        RETURN "OUT OF STOCK"
    ELSE IF stock <= 2 THEN
        RETURN "CRITICAL"
    ELSE IF stock <= 5 THEN
        RETURN "LOW STOCK"
    ELSE
        RETURN "AVAILABLE"
    END IF
END FUNCTION
```

## 3. `checkInventory(products, inventory, storeId)`
```text
FUNCTION checkInventory(products, inventory, storeId)
    PRINT "Product ID: "
    READ productId
    IF read fails THEN
        RETURN
    END IF
    IF productId is not empty AND last char is '\r' THEN
        remove last char from productId
    END IF

    idx <- -1
    FOR i FROM 0 TO products.size() - 1 DO
        IF products[i].productId == productId THEN
            idx <- i
            BREAK
        END IF
    END FOR

    IF idx == -1 THEN
        PRINT "Product '" + productId + "' not found."
        RETURN
    END IF

    stock <- getStock(inventory, storeId, productId)
    status <- stockStatus(stock)
    PRINT productId + " " + products[idx].name + " at " + storeId + ": " + stock + " " + status
END FUNCTION
```

## 4. `checkPromotion(products, promotions)`
```text
FUNCTION checkPromotion(products, promotions)
    PRINT "Product ID: "
    READ productId
    IF read fails THEN
        RETURN
    END IF
    IF productId is not empty AND last char is '\r' THEN
        remove last char from productId
    END IF

    idx <- -1
    FOR i FROM 0 TO products.size() - 1 DO
        IF products[i].productId == productId THEN
            idx <- i
            BREAK
        END IF
    END FOR

    IF idx == -1 THEN
        PRINT "Product '" + productId + "' not found."
        RETURN
    END IF

    PRINT "Promotions for " + productId + " (" + products[idx].name + "):"
    count <- 0
    FOR i FROM 0 TO promotions.size() - 1 DO
        IF promotions[i].productId == productId THEN
            PRINT "- " + promotions[i].promoId + ": " + promotions[i].discountPercent + "% OFF (min qty: " + promotions[i].minQuantity + ")"
            count <- count + 1
        END IF
    END FOR

    IF count == 0 THEN
        PRINT "No promotions available for this product."
    END IF
END FUNCTION
```