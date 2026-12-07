# SmartRetail – P4: Retail Staff Assistant

Group F02-G04 – Fundamentals of Programming (C++)

## Members & Lecturer

| Role | Name | Student ID | GitHub |
|------|------|------------|--------|
| Leader | Đinh Minh Thư | 31261028907 | minhthudinh |
| Member | Lê Bùi Minh Kha | 31261028877 | khakhavakhakha |
| Member | Nguyễn Long Kiều Thy | 31261028910 | thynguyen72 |
| Member | Thi Tuấn An | 31261028856 | mickeyan2011 |

Lecturer: Lê Văn Thể

## Specification

**Input**
- Command: `p4 <data_folder> [store_id]` (default store is S001)
- `products.csv`: product_id, name, category, brand, price, rating
- `inventory.csv`: store_id, product_id, stock
- `promotions.csv`: promo_id, product_id, discount_percent, min_quantity
- Keyboard: menu option, product ID or keyword, quantity, y/n

**Processing**
- Read the CSV files into vectors of structs. Bad lines are skipped with a warning to cerr.
- Menu loop with switch:
  - 1 – Search product by ID or keyword
  - 2 – Check inventory (OUT OF STOCK / CRITICAL / LOW STOCK / AVAILABLE)
  - 3 – Check promotions of a product
  - 4 – Checkout: cart with many lines, check stock, confirm before deducting stock
  - 0 – Exit
- Final price = price × quantity × (100 − discount) / 100. Only promotions with quantity ≥ min_quantity are used, and the highest discount is chosen.

**Output**
- Product info, stock status, promotions, cart lines and total printed on the console.
- Money is printed with thousands separators (e.g. 3,231,000 VND).
- Error messages for wrong input.

## Build & Run

```
g++ -std=c++17 -Wall -Wextra -o p4 src/*.cpp
./p4 data/sample S001
```

## Assumptions
- A line with a duplicate product_id, or a duplicate store_id + product_id pair, is skipped (the first line is kept). A rating must be from 0 to 5.
- The first line of each CSV file is a header.
- If a product has no stock line for the store, its stock is 0.
- Stock is only deducted in memory, the CSV files are not changed.
- min_quantity must be an integer >= 1. Rows where it is not a number or is less than 1 are skipped with a warning.

## Boundaries
- The program only reads and shows data, it does not save anything to files.
- It does not store any payment data (card number, CVV), it only prints the accepted payment methods.
- Only keys 1–4 are required. Keys 5 and 6 (extension) are not done yet.

## Task assignment table

| ID | Task | Function / file | Assignee | Reviewer | Flowchart | PR |
|----|------|-----------------|----------|----------|-----------|----|
| T01 | Repo skeleton, structs, README | .gitignore, PR template, src/main.cpp, README.md | Thư | Kha | not needed |#1, #2, #3, #5, #6, #7, #9|
| T02 | Best promotion and final price (**core function**) | bestPromotion(), finalPrice() | Thư | Thy | yes | #8 |
| T03 | Menu loop and program entry | showMenu(), main() | Thư | An | yes | #15, #22, #26 |
| T04 | String and number utilities | splitLine(), toInt(), toLower(), formatMoney() | An | Thư | yes |#10 |
| T05 | Read products.csv and inventory.csv | loadProducts(), loadInventory() | Thy | An | yes | #11, #21 |
| T06 | Architecture doc | docs/architecture.md | Kha | An | not needed | #13 |
| T07 | Read promotions.csv (skip bad lines) | loadPromotions() | Kha | Thy | yes | #12 |
| T08 | Key 1: search product | searchProduct() | Kha | Thư | yes |#19 |
| T09 | Keys 2, 3: inventory, promotion | getStock(), checkInventory(), stockStatus(), checkPromotion() | An | Kha | yes | #18 |
| T10 | Sort and recursive binary search | sortProducts(), findProduct() | Thy | Thư | yes |#17|
| T11 | Key 4: checkout | checkout(), confirm() | Kha | Thy | yes |#20 |
| T12 | Slides | docs/slides.pdf | An | Kha | not needed | #25 |
| T13 | Test cases TC01–TC07 | tests/test_cases.md, tests/inputs/ | Thy | An | not needed |#24|

## AI usage
- Claude (Thư): GitHub workflow, README structure, and help with the T02 and T03 code and flowcharts (tested and checked by Thư).
- Claude (Thy): used to write and check the T05 code, flowcharts and pseudocode (including the issue #16 fix), and to help with Git. Thy inserted the flowcharts into draw.io, adjusted and checked them against the code, exported the PNGs and tested the code.
- Gemini (Thy): used to draft T10 code, pseudocode, flowchart layout suggestions, and Git workflow instructions, then refined in draw.io and verified/tested by Thy.
- Claude (Thy): also used to draft tests/test_cases.md (T13) from the outputs Thy ran; Thy ran all test inputs and checked the results.
- Claude (Kha): used to draft T11 checkout code, pseudocode, and flowchart structure, troubleshoot edge cases, and refine PR feedback; Kha drew/updated the flowcharts in draw.io, reviewed, and tested the code across datasets.
- Gemini (An): used to clarify C++17 constraints (avoiding stoi, handling \r and integer overflow), verify edge cases for T04 utilities and T09 inventory/promotion checks, format Markdown pseudocode and flowcharts, and troubleshoot Git workflow. T12 used Gemini to outline slide structure and verify technical details against the codebase and tests.
