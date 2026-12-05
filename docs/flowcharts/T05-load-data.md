# T05 -- Load products and inventory 

Three functions in `src/load_data.cpp`: `toRating` (helper, only in this file), `loadProducts`, `loadInventory`.
In every pseudocode below, each IF / WHILE is one diamond in the flowchart, and the step numbers (`// step N`) match the numbers inside the flowchart shapes.

Rules for both loaders:

- Never crash. A bad line is skipped, a warning with the line number is printed to `cerr`, and reading continues.
- The header is line 1, so the first data line is line 2.
- A blank line is an empty line or a line that only contains `'\r'`. It is skipped without a warning.
- Warning format: `Warning: products.csv line 7 skipped (invalid price)`.
- Numbers are read with `toInt` only (no `stoi`, no `stod`).
- The function returns `false` only when the file cannot be opened. It returns `true` even if 0 lines are valid.
- Extra rule added in T05 (not in the brief): a line with an empty `product_id` (products) or an empty `store_id` / `product_id` (inventory) is skipped.
- Extra rule (issue #16): a rating must be from 0 to 5. A rating above 5 is invalid.
- Extra rule (issue #16): a line with a duplicate product_id (products) or a duplicate store_id + product_id pair (inventory) is skipped. The first line is kept.
---

## 1. toRating(text, value)

Purpose: turn text like "4.7" into the number 4.7 without `stod`. `toInt` cannot read a dot, so the text is cut at the dot, each side is read with `toInt`, and the two parts are joined.
Example: "4.7" -> whole = 4, frac = 7, divisor = 10 -> 4 + 7 / 10 = 4.7.

![toRating flowchart](T05-to-rating.png)

### Pseudocode

```
FUNCTION toRating(text, value)
    IF text is empty OR text starts with '-' THEN                  // step 1
        RETURN false
    END IF

    dotPos = position of the first '.' in text (-1 if none)        // step 2

    IF dotPos == -1 THEN                                           // step 3
        IF toInt(text, whole) fails THEN                           // step 4
            RETURN false
        END IF
        value = whole                                              // step 5
        RETURN true
    END IF

    wholeText = text before '.'                                    // step 6
    fracText  = text after '.'

    IF fracText is empty THEN                                      // step 7
        RETURN false
    END IF

    IF toInt(wholeText, whole) fails THEN                          // step 8
        RETURN false
    END IF

    divisor = 1                                                    // step 9
    i = 0
    WHILE i < length of fracText                                   // step 10
        IF fracText[i] is not a digit THEN                         // step 11
            RETURN false
        END IF
        divisor = divisor * 10                                     // step 12
        i = i + 1
    END WHILE

    IF toInt(fracText, frac) fails THEN                            // step 13
        RETURN false
    END IF

    value = whole + frac / divisor        // use double division   // step 14
    RETURN true
END FUNCTION
```

| text | result |
|------|--------|
| "4.7" | true, 4.7 |
| "5" | true, 5.0 |
| "4.05" | true, 4.05 (divisor = 100) |
| "", "abc", "-1", "-0.5", "4.", ".5", "4.7.1", "4.-5" | false |

---

## 2. loadProducts(folder, products)

Purpose: read `products.csv`, skip bad lines with a warning, keep good lines.
Columns: 0 product_id, 1 name, 2 category, 3 brand, 4 price, 5 rating.

![loadProducts flowchart](T05-load-products.png)

### Pseudocode

```
FUNCTION loadProducts(folder, products)
    OPEN file folder + "/products.csv"                             // step 1
    IF the file cannot be opened THEN                              // step 2
        PRINT "Error: cannot open folder/products.csv" to cerr
        RETURN false
    END IF

    READ the first line and ignore it (header)                     // step 3
    lineNumber = 1

    WHILE a next line can be read                                  // step 4
        lineNumber = lineNumber + 1                                // step 5

        IF line is blank THEN                                      // step 6
            CONTINUE
        END IF

        cols = splitLine(line, ',')                                // step 7

        IF cols.size() is not 6 THEN                               // step 8
            WARN (lineNumber, "expected 6 fields")
            CONTINUE
        END IF

        IF cols[0] is empty THEN                                   // step 9
            WARN (lineNumber, "empty product_id")
            CONTINUE
        END IF

        IF toInt(cols[4], price) fails OR price < 0 THEN           // step 10
            WARN (lineNumber, "invalid price")
            CONTINUE
        END IF

        IF toRating(cols[5], rating) fails OR rating > 5 THEN      // step 11
            WARN (lineNumber, "invalid rating")
            CONTINUE
        END IF

        IF a product with the same product_id is already in products THEN   // step 12
            WARN (lineNumber, "duplicate product_id <id>")
            CONTINUE
        END IF

        CREATE a Product from cols[0..3], price, rating            // step 13
        ADD it to the end of products
    END WHILE

    RETURN true
END FUNCTION
```

WARN (line, reason) = print `Warning: products.csv line <line> skipped (<reason>)` to `cerr`.

---

## 3. loadInventory(folder, inventory)

Purpose: same idea as loadProducts, but the file has 3 columns.
Columns: 0 store_id, 1 product_id, 2 stock.

![loadInventory flowchart](T05-load-inventory.png)

### Pseudocode

```
FUNCTION loadInventory(folder, inventory)
    OPEN file folder + "/inventory.csv"                            // step 1
    IF the file cannot be opened THEN                              // step 2
        PRINT "Error: cannot open folder/inventory.csv" to cerr
        RETURN false
    END IF

    READ the first line and ignore it (header)                     // step 3
    lineNumber = 1

    WHILE a next line can be read                                  // step 4
        lineNumber = lineNumber + 1                                // step 5

        IF line is blank THEN                                      // step 6
            CONTINUE
        END IF

        cols = splitLine(line, ',')                                // step 7

        IF cols.size() is not 3 THEN                               // step 8
            WARN (lineNumber, "expected 3 fields")
            CONTINUE
        END IF

        IF cols[0] is empty OR cols[1] is empty THEN               // step 9
            WARN (lineNumber, "empty store_id or product_id")
            CONTINUE
        END IF

        IF toInt(cols[2], stock) fails OR stock < 0 THEN           // step 10
            WARN (lineNumber, "invalid stock")
            CONTINUE
        END IF

        IF an item with the same store_id AND product_id is already in inventory THEN   // step 11
            WARN (lineNumber, "duplicate <store_id>,<product_id>")
            CONTINUE
        END IF

        CREATE an Inventory item from cols[0], cols[1], stock      // step 12
        ADD it to the end of inventory
    END WHILE

    RETURN true
END FUNCTION
```

WARN (line, reason) = print `Warning: inventory.csv line <line> skipped (<reason>)` to `cerr`.



