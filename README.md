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