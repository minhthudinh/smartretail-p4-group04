# Task T11 - Checkout Calculator & Confirm Pseudocode

## 1. `resolveProductIndex(products, productId)`

![resolveProductIndex Flowchart](T11_resolveProductIndex.drawio.png)

1. If `products` is empty, return `-1`.
2. Call recursive binary search `findProduct(products, productId, 0, products.size() - 1)` -> `idx`.
3. If `idx != -1`, return `idx`.
4. Loop `i = 0` to `products.size() - 1`:
   - If `products[i].productId == productId`, return `i`.
5. Return `-1`.

## 2. `findInventoryIndex(inventory, storeId, productId)`
1. Loop `i = 0` to `inventory.size() - 1`:
   - If `inventory[i].storeId == storeId` AND `inventory[i].productId == productId`, return `i`.
2. Return `-1`.

## 3. `confirm(question)`

![confirm Flowchart](T11_confirm.drawio.png)

1. Loop forever until valid answer or EOF:
   - Print `question` followed by `": "`.
   - Read line via `getline(cin, line)`; if EOF, return `false`.
   - Trim `\r` and surrounding spaces.
   - If `line.size() == 1`:
     - Let `ch = tolower(line[0])`.
     - If `ch == 'y'`, return `true`.
     - If `ch == 'n'`, return `false`.
   - Print `"Please enter y or n."`.

## 4. `checkout(products, inventory, promotions, storeId)`

![T11 Checkout Flowchart](T11_Checkout.drawio.png)

1. Initialize empty `cart` list.
2. Loop to collect cart lines:
   - Print `"Product ID (Enter to finish): "` and read line via `getline`.
   - If EOF: print `"\n"` and return (stock unchanged).
   - Trim `\r` and spaces -> `productId`.
   - If `productId.empty()`, break loop.
   - Find `pIdx = resolveProductIndex(products, productId)`.
   - If `pIdx == -1`: print `Product "{id}" not found.` and continue loop.
   - Print `"Quantity: "` and read line via `getline`.
   - If EOF: print `"\n"` and return (stock unchanged).
   - Trim `\r` and spaces -> `qtyStr`, parse with `toInt(qtyStr, qty)`.
   - If `!toInt` OR `qty <= 0`: print `"Rejected: invalid quantity."` and continue loop.
   - Get `currentStock = getStock(inventory, storeId, products[pIdx].productId)`.
   - Initialize `alreadyInCart = 0`, `existingCartPos = -1`.
   - Loop `i = 0` to `cart.size() - 1`:
     - If `cart[i].productIdx == pIdx`: add `cart[i].quantity` to `alreadyInCart`, set `existingCartPos = i`.
   - If `alreadyInCart + qty > currentStock`:
     - Compute `remaining = currentStock - alreadyInCart`.
     - Print `Rejected: only {remaining} more available.` and continue loop.
   - Compute `totalQty = alreadyInCart + qty`, `promoIdx = bestPromotion(promotions, products[pIdx].productId, totalQty)`.
   - Set `discount = (promoIdx != -1) ? promotions[promoIdx].discountPercent : 0`.
   - Compute `lineTotal = finalPrice(products[pIdx].price, totalQty, discount)`.
   - If `existingCartPos != -1`: update `cart[existingCartPos]` (`quantity`, `promoIdx`, `lineTotal`).
   - Else: append new `CartItem` to `cart`.
3. If `cart.empty()`: print `"Cart is empty."` and return.
4. Print `"CART"`, set `grandTotal = 0`, and loop `i = 0` to `cart.size() - 1`:
   - Print item line (`productId`, `name`, `x{quantity}`, `formatMoney(lineTotal) VND`).
   - If `cart[i].promoIdx != -1`: print ` ({promoId} -{discountPercent}%)`.
   - Print `"\n"` and add `cart[i].lineTotal` to `grandTotal`.
5. Print `TOTAL: {formatMoney(grandTotal)} VND` and `"Accepted payment: Cash | Card (at the POS terminal) | QR"`.
6. Call `confirm("Confirm sale and deduct stock? (y/n)")`:
   - If `false`: print `"Checkout cancelled. Stock unchanged."` and return.
   - If `true`: loop `i = 0` to `cart.size() - 1`:
     - Find `invIdx = findInventoryIndex(inventory, storeId, products[cart[i].productIdx].productId)`.
     - If `invIdx != -1`: deduct `cart[i].quantity` from `inventory[invIdx].stock` (clamp at `0` if `< 0`).
   - Print `Stock deducted for {N} lines.` (`N = cart.size()`) and return.
