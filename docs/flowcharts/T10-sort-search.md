# T10 - sortProducts and findProduct (sort_search.cpp)

## sortProducts

![sortProducts flowchart](T10-sort-products.drawio.png)

```
sortProducts(products):
    n = size of products
    for i from 0 to n - 2:
        minIndex = i
        for j from i + 1 to n - 1:
            if products[j].productId < products[minIndex].productId:
                minIndex = j
        if minIndex != i:
            swap products[i] and products[minIndex]
```

## findProduct (recursive binary search)

![findProduct flowchart](T10-find-product.drawio.png)

```
findProduct(products, productId, low, high):
    if low > high:
        return -1                                   // not found
    mid = low + (high - low) / 2
    if products[mid].productId == productId:
        return mid                                  // found
    if productId < products[mid].productId:
        return findProduct(products, productId, low, mid - 1)    // search left half
    return findProduct(products, productId, mid + 1, high)       // search right half
```

Called as `findProduct(products, id, 0, (int)products.size() - 1)`.
`products` must be sorted first (main calls `sortProducts` once after loading).
