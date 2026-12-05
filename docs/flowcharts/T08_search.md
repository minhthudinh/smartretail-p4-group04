# Task T08 - searchProduct Pseudocode

## Function Signature
`void searchProduct(const vector<Product>& products, const vector<Inventory>& inventory, const vector<Promotion>& promotions, const string& storeId)`

## Algorithm
1. Print prompt `"Product ID or keyword: "` and read `query` with `std::getline(cin, query)`, stripping trailing `\r`.
2. If `cin.eof()` and no input was read, print newline and `return`.
3. Compute `lowerQuery = toLower(query)`.
4. If `lowerQuery` is empty:
   - Print `"No matching products found."` and `return`.
5. Initialize empty list `matchedIndices` and set `i = 0`.
6. Loop while `i < products.size()`:
   - If `toLower(products[i].productId) == lowerQuery` OR `toLower(products[i].name)` contains `lowerQuery`:
     - Append `i` to `matchedIndices`.
   - Increment `i` by 1.
7. If `matchedIndices` is empty:
   - Print `"No matching products found."` and `return`.
8. If `matchedIndices.size() > 1`:
   - Loop through each matched index `idx` in `matchedIndices`:
     - Print `products[idx].productId - products[idx].name - formatMoney(products[idx].price) VND`.
   - `return`.
9. When `matchedIndices.size() == 1` (let `p = products[matchedIndices[0]]`):
   - Query `stock = getStock(inventory, storeId, p.productId)` and `status = stockStatus(stock)`.
   - Find `promoIdx = bestPromotion(promotions, p.productId, 1)`.
   - If `promoIdx != -1`:
     - Set `discount = promotions[promoIdx].discountPercent`.
   - Else:
     - Set `discount = 0`.
   - Compute `finalAmt = finalPrice(p.price, 1, discount)`.
   - Print product details (`Product`, `Category | Brand | Rating`, `Price`).
   - Print `Stock: <stock> - <status>`.
   - If `promoIdx != -1`:
     - Print `Promotion: <promoId> - <discountPercent>% OFF`.
   - Else:
     - Print `Promotion: None`.
   - Print `Final price: <formatMoney(finalAmt)> VND` and `return`.
