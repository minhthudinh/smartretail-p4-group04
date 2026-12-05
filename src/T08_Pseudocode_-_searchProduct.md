# Pseudocode — T08: `searchProduct` (Key 1)

```text
FUNCTION searchProduct(products, inventory, promotions, storeId):
    PRINT "Product ID or keyword: "
    READ line FROM standard input

    IF EOF is reached AND line is empty:
        RETURN

    IF line ends with '\r':
        REMOVE trailing '\r' FROM line

    lowerQuery <- toLower(line)
    matchedIndices <- empty list of integers

    IF lowerQuery is NOT empty:
        FOR i <- 0 TO length(products) - 1:
            IF toLower(products[i].productId) == lowerQuery OR
               toLower(products[i].name) CONTAINS lowerQuery:
                APPEND i TO matchedIndices

    IF length(matchedIndices) == 0:
        PRINT "No matching products found."
        RETURN

    IF length(matchedIndices) > 1:
        FOR EACH idx IN matchedIndices:
            p <- products[idx]
            PRINT p.productId, " - ", p.name, " - ", formatMoney(p.price), " VND"
        RETURN

    // Exactly 1 product matches
    p <- products[matchedIndices[0]]
    stock <- getStock(inventory, storeId, p.productId)
    promoIdx <- bestPromotion(promotions, p.productId, 1)

    IF promoIdx != -1:
        discount <- promotions[promoIdx].discountPercent
    ELSE:
        discount <- 0

    priceAfterPromo <- finalPrice(p.price, 1, discount)

    PRINT "Product: ", p.name, " (", p.productId, ")"
    PRINT "Category: ", p.category, " | Brand: ", p.brand, " | Rating: ", p.rating
    PRINT "Price: ", formatMoney(p.price), " VND"
    PRINT "Stock: ", stock, " ", stockStatus(stock)
    IF promoIdx != -1:
        PRINT "Promotion: ", promotions[promoIdx].promoId, " ", discount, "% OFF"
    ELSE:
        PRINT "Promotion: None"
    PRINT "Final price: ", formatMoney(priceAfterPromo), " VND"
END FUNCTION
```