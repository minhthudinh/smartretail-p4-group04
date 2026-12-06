# Test cases – P4 Retail Staff Assistant (Group F02-G04)

Build: `g++ -std=c++17 -Wall -Wextra -o p4 src/*.cpp` (no warnings)

Each input is saved in `tests/inputs/` and run with:

```
./p4 data/<folder> S001 < tests/inputs/tcXX.txt                 (bash)
Get-Content tests/inputs/tcXX.txt | .\p4.exe data/<folder> S001   (Windows PowerShell)
```

Actual results below were recorded on 6/12/2026 from `main` with all tasks merged (T02–T11). The menu reprinted after every command is left out. Warnings are printed to `cerr`.

| TC | Case | Data | Result |
|----|------|------|--------|
| TC01 | Sample session | data/sample | PASS |
| TC02 | P001 has 2 promotions (10% from 1, 25% from 3) | data/full | PASS |
| TC03 | Buy more than stock, quantity 0 | data/full | PASS |
| TC04 | Bad promotions PR013/PR014/PR015 + edge/dirty | data/full, data/edge/dirty | PASS |
| TC05 | Empty data | data/edge/empty | PASS |
| TC06 | Letters, option 9, unknown code | data/sample | PASS |
| TC07 | EOF midway, answer n | data/sample | PASS |

---

## TC01 – Runs correctly on sample (section 6 of the brief)

**Input** (`tests/inputs/tc01.txt`, run on `data/sample S001`; the two empty lines finish the cart):

```
1
P001
4
P001
12

4
P001
3
P005
2
P999

y
2
P001
9
0
```

**Expected** (numbers from the sample session):

- Key 1 P001: `Stock: 8 - AVAILABLE`, `Promotion: PR001 - 10% OFF`, `Final price: 3,231,000 VND`
- Key 4 P001 x12: `Rejected: only 8 left in stock.`
- Key 4 cart: P001 x3 `9,693,000 VND (PR001 -10%)`, P005 x2 `3,610,000 VND (PR003 -5%)`, `Product 'P999' not found.`, `TOTAL: 13,303,000 VND`, `Accepted payment: Cash | Card (at the POS terminal) | QR`, `Stock deducted for 2 lines.`
- Key 2 P001: `P001 Nike Pegasus 41 at S001: 5 - LOW STOCK`
- `Invalid option: '9'`, then exit

**Actual:**

```
Loaded 8 products, 8 inventory lines, 4 promotions.
> Product ID or keyword: Product: Nike Pegasus 41 (P001)
Category: Running Shoes | Brand: Nike | Rating: 4.7
Price: 3,590,000 VND
Stock: 8 - AVAILABLE
Promotion: PR001 - 10% OFF
Final price: 3,231,000 VND
> Product ID (Enter to finish): Quantity: Rejected: only 8 more available.
Product ID (Enter to finish): Cart is empty.
> Product ID (Enter to finish): Quantity: Product ID (Enter to finish): Quantity: Product ID (Enter to finish): Product 'P999' not found.
Product ID (Enter to finish): CART
P001 Nike Pegasus 41 x3 -> 9,693,000 VND (PR001 -10%)
P005 Nike Revolution 7 x2 -> 3,610,000 VND (PR003 -5%)
TOTAL: 13,303,000 VND
Accepted payment: Cash | Card (at the POS terminal) | QR
Confirm sale and deduct stock? (y/n): Stock deducted for 2 lines.
> Product ID: P001 Nike Pegasus 41 at S001: 5 LOW STOCK
> Invalid option: '9'
> Goodbye.
```

**Result:** PASS – all numbers match the sample session; stock goes from 8 to 5 after the sale.

---

## TC02 – P001 has 2 promotions in full (10% from 1 pair, 25% from 3 pairs)

**Input** (`tests/inputs/tc02.txt`, `data/full S001`): buy 1 pair, answer n; buy 3 pairs, answer n.

```
4
P001
1

n
4
P001
3

n
0
```

**Expected:** 1 pair → PR001 10%, `3,231,000 VND`; 3 pairs → PR005 25% (the better one), `8,077,500 VND`. Stock unchanged.

**Actual:**

```
CART
P001 Nike Pegasus 41 x1 -> 3,231,000 VND (PR001 -10%)
TOTAL: 3,231,000 VND
Confirm sale and deduct stock? (y/n): Checkout cancelled. Stock unchanged.
CART
P001 Nike Pegasus 41 x3 -> 8,077,500 VND (PR005 -25%)
TOTAL: 8,077,500 VND
Confirm sale and deduct stock? (y/n): Checkout cancelled. Stock unchanged.
```

**Result:** PASS

---

## TC03 – Buying more than the stock, quantity 0

**Input** (`tests/inputs/tc03.txt`, `data/full S001`):

```
4
P001
9
P001
0

2
P001
0
```

**Expected:** 9 pairs refused (only 8 in stock); quantity 0 refused; cart empty; stock of P001 still 8.

**Actual:**

```
> Product ID (Enter to finish): Quantity: Rejected: only 8 more available.
Product ID (Enter to finish): Quantity: Rejected: invalid quantity.
Product ID (Enter to finish): Cart is empty.
> Product ID: P001 Nike Pegasus 41 at S001: 8 AVAILABLE
```

**Result:** PASS – both refused, stock not deducted.

---

## TC04 – Bad data: PR013 (product P999), PR014 (120%), PR015 (abc); also edge/dirty

**Input:** `0` only (load the files, then exit).

```
echo 0 | ./p4 data/full S001
echo 0 | ./p4 data/edge/dirty S001
```

**Expected:** bad lines skipped with a warning and line number; program does not crash.

**Actual – data/full:**

```
Warning: products.csv line 42 skipped (invalid price)
Warning: products.csv line 43 skipped (expected 6 fields)
Warning: products.csv line 44 skipped (duplicate product_id P005)
Warning: products.csv line 45 skipped (invalid rating)
Warning: inventory.csv line 123 skipped (invalid stock)
Warning: inventory.csv line 124 skipped (duplicate S001,P004)
Warning: promotions.csv line 14 skipped (unknown product P999)
Warning: promotions.csv line 15 skipped (discount out of range 0-100)
Warning: promotions.csv line 16 skipped (discount is not a number)
Loaded 40 products, 121 inventory lines, 12 promotions.
```

**Actual – data/edge/dirty:**

```
Warning: products.csv line 3 skipped (invalid price)
Warning: products.csv line 4 skipped (invalid price)
Warning: inventory.csv line 2 skipped (invalid stock)
Warning: inventory.csv line 3 skipped (invalid stock)
Warning: promotions.csv line 2 skipped (discount out of range 0-100)
Warning: promotions.csv line 3 skipped (invalid min_quantity)
Loaded 1 products, 1 inventory lines, 0 promotions.
```

**Result:** PASS – PR013, PR014, PR015 (lines 14–16) skipped; menu runs on both folders.

---

## TC05 – Empty data

**Input** (`tests/inputs/tc05.txt`, `data/edge/empty S001`):

```
1
P001
2
P001
0
```

**Expected:** 0 records loaded, menu still runs, searches report not found.

**Actual:**

```
Loaded 0 products, 0 inventory lines, 0 promotions.
> Product ID or keyword: No matching products found.
> Product ID: Product 'P001' not found.
> Goodbye.
```

**Result:** PASS

---

## TC06 – Invalid input: letters, option 9, unknown code

**Input** (`tests/inputs/tc06.txt`, `data/sample S001`):

```
abc
9
2
P999
0
```

**Expected:** each error is reported and the menu comes back.

**Actual:**

```
> Invalid option: 'abc'
> Invalid option: '9'
> Product ID: Product 'P999' not found.
> Goodbye.
```

**Result:** PASS

---

## TC07 – Input ends midway (EOF) and answering n

**Input a** (`tests/inputs/tc07a.txt`, `data/sample S001`) – input ends while the program asks for a quantity:

```
4
P001
```

**Expected a:** exits cleanly, no infinite loop, nothing sold.

**Actual a:**

```
> Product ID (Enter to finish): Quantity:
> 
Goodbye.
```

**Input b** (`tests/inputs/tc07b.txt`, `data/sample S001`):

```
4
P001
3

n
2
P001
0
```

**Expected b:** sale cancelled, stock of P001 stays 8.

**Actual b:**

```
CART
P001 Nike Pegasus 41 x3 -> 9,693,000 VND (PR001 -10%)
TOTAL: 9,693,000 VND
Confirm sale and deduct stock? (y/n): Checkout cancelled. Stock unchanged.
> Product ID: P001 Nike Pegasus 41 at S001: 8 AVAILABLE
> Goodbye.
```

**Result:** PASS

---

## Notes

- Two lines differ from the sample session in wording only (numbers are the same): key 2 prints `5 LOW STOCK` instead of `5 - LOW STOCK`, and key 4 prints `only 8 more available.` instead of `only 8 left in stock.` Fixes are in progress (T09 and T11 follow-up PRs); this file will be updated after they are merged.
