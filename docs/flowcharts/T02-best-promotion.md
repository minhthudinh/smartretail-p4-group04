# T02 – Best promotion and final price (Thư)

Core function of P4 (brief section 5, session 1 row). Code: `src/pricing.cpp`.

## bestPromotion(promotions, productId, quantity)

Rule from the brief: a promotion applies only when quantity ≥ min_quantity; if several qualify, take the highest discount.

![bestPromotion flowchart](T02-best-promotion.drawio.png)

### Pseudocode

```
FUNCTION bestPromotion(promotions, productId, quantity)
    best ← -1
    FOR i ← 0 TO size(promotions) - 1
        IF promotions[i].productId ≠ productId THEN
            CONTINUE                         // promotion of another product
        END IF
        IF quantity < promotions[i].minQuantity THEN
            CONTINUE                         // not enough items for this promotion
        END IF
        IF best = -1 OR promotions[i].discountPercent > promotions[best].discountPercent THEN
            best ← i                         // first qualifying one, or a higher discount
        END IF
    END FOR
    RETURN best                              // index of the best promotion, or -1
END FUNCTION
```

Notes:
- No promotion for the product, or quantity too small → returns -1 (no discount).
- Two promotions with the same discount → the first one is kept (`>`, not `>=`).

## finalPrice(price, quantity, discountPercent)

```
FUNCTION finalPrice(price, quantity, discountPercent)
    RETURN price × quantity × (100 - discountPercent) / 100     // long long, divide last
END FUNCTION
```

If `bestPromotion` returns -1, call `finalPrice` with `discountPercent = 0`.

## Checked cases

| Data | Buy | Chosen promotion | Final price (VND) |
|------|-----|------------------|-------------------|
| sample | P001 × 1 | PR001 (10%) | 3,231,000 |
| sample | P001 × 3 | PR001 (10%) | 9,693,000 |
| sample | P005 × 2 | PR003 (5%) | 3,610,000 |
| sample | P005 × 1 | none (min 2) | 1,900,000 |
| full (TC02) | P001 × 1 | PR001 (10%) | 3,231,000 |
| full (TC02) | P001 × 3 | PR005 (25%) | 8,077,500 |
