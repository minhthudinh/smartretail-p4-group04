# Task T11 - Checkout Calculator & Confirm Pseudocode

## `confirm(question)`
1. Loop until a valid response or EOF is reached:
   - Print `question` followed by `": "`.
   - Read a line via `getline(cin, line)`; if EOF, return `false`.
   - Strip trailing `\r` and surrounding whitespace.
   - If length is 1 and lowercase character is `'y'`, return `true`.
   - If length is 1 and lowercase character is `'n'`, return `false`.
   - Print `"Please enter y or n."` and repeat.

## `checkout(products, inventory, promotions, storeId)`
1. Initialize empty `cart` list.
2. Loop to collect cart lines:
   - Print `"Product ID (Enter to finish): "` and read line via `getline`.
   - On EOF, print newline and return without modifying `inventory`.
   - Trim `\r` and whitespace; if empty, break out of input loop.
   - Look up `productId` in `products` (`findProduct` with fallback scan). If not found, print `"Product '<id>' not found."` and continue.
   - Prompt `"Quantity: "` and read line via `getline`. On EOF, print newline and return.
   - Parse integer with `toInt`; if invalid or `qty <= 0`, print `"Rejected: invalid quantity."` and continue.
   - Query current store stock via `getStock(inventory, storeId, productId)` and sum any existing quantity for the same product already in `cart`.
   - If `alreadyInCart + qty > currentStock`, print `"Rejected: only <stock> left in stock."` and continue.
   - Compute `promoIdx = bestPromotion(promotions, productId, alreadyInCart + qty)` and `lineTotal = finalPrice(price, alreadyInCart + qty, discount)`.
   - Update existing `cart` entry if present, otherwise append a new `CartItem`.
3. If `cart` is empty, print `"Cart is empty."` and return.
4. Print `CART` header, each item (`productId`, `name`, `x<qty>`, `formatMoney(lineTotal) VND`, and active promotion if any), `TOTAL: <amount> VND`, and `Accepted payment: Cash | Card (at the POS terminal) | QR`.
5. Call `confirm("Confirm sale and deduct stock? (y/n)")`:
   - If `false`, print `"Checkout cancelled. Stock unchanged."` and return.
   - If `true`, deduct each item's quantity from the matching `(storeId, productId)` entry in `inventory` and print `"Stock deducted for <N> lines."`.