# T07 -- Load promotions (Kha)

## loadPromotions(folder, products, promotions)

![loadPromotions flowchart](T07-load-promotions.png)

### Pseudocode

```
FUNCTION loadPromotions(folder, products, promotions)
    OPEN file folder + "/promotions.csv"
    IF file cannot be opened THEN
        PRINT "Error: cannot open <path>" to cerr
        RETURN false
    END IF

    READ and discard the header line
    lineNumber = 1

    WHILE a line can be read
        lineNumber = lineNumber + 1
        IF line is empty THEN CONTINUE

        fields = splitLine(line, ',')

        IF fields has not exactly 4 elements THEN
            WARN "expected 4 fields"; CONTINUE
        IF fields[1] (product_id) is not in products THEN
            WARN "unknown product <id>"; CONTINUE
        IF toInt(fields[2], discount) is false THEN
            WARN "discount is not a number"; CONTINUE
        IF discount < 0 OR discount > 100 THEN
            WARN "discount out of range 0-100"; CONTINUE
        IF toInt(fields[3], minQuantity) is false OR minQuantity < 1 THEN
            WARN "invalid min_quantity"; CONTINUE

        CREATE promotion from fields[0], fields[1], discount, minQuantity
        ADD promotion to promotions
    END WHILE

    CLOSE file
    RETURN true
END FUNCTION

(WARN = print "Warning: promotions.csv line <lineNumber> skipped (<reason>)" to cerr)
```

## productExists(products, productId)  (hàm phụ, static)

```
FUNCTION productExists(products, productId)
    FOR each product p in products
        IF p.productId == productId THEN RETURN true
    END FOR
    RETURN false
END FUNCTION
```
