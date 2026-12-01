# T07 -- Load promotions (Kha)

## 1. loadPromotions(folder, products, promotions)

Flowchart: `T07-load-promotions.png` (source: `T07-load-promotions.drawio`)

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

        IF fields does not have exactly 4 elements THEN
            WARN "expected 4 fields"; CONTINUE
        IF productExists(products, fields[1]) is false THEN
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

## 2. productExists(products, productId)

Flowchart: `T07-product-exists.png` (source: `T07-product-exists.drawio`)

![productExists flowchart](T07-product-exists.png)

### Pseudocode

```
FUNCTION productExists(products, productId)
    FOR i = 0 TO products.size() - 1
        IF products[i].productId == productId THEN
            RETURN true
        END IF
    END FOR
    RETURN false
END FUNCTION
```
