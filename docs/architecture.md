# SmartRetail P4 -- Architecture

## 1. Files in `src/`

| File | Responsibility | Assignee |
|---|---|---|
| `smartretail.h` | Declares the 3 structs and function prototypes for the entire project | Thư (T01 – do not modify) |
| `main.cpp` | Parses CLI arguments (`folder` + `storeId`), calls data loaders, runs the menu loop (`showMenu`, `main`) | Thư (T03) |
| `utils.cpp` | `splitLine`, `toInt`, `toLower`, `formatMoney` | An (T04) |
| `load_data.cpp` | `loadProducts`, `loadInventory` | Thy (T05) |
| `load_promotions.cpp` | `loadPromotions` (validates and skips malformed lines) | Kha (T07) |
| `pricing.cpp` | `bestPromotion`, `finalPrice` | Thư (T02) |
| `search.cpp` | `searchProduct` (Key 1: search product by ID or keyword) | Kha (T08) |
| `inventory_promotion.cpp` | `getStock`, `stockStatus`, `checkInventory`, `checkPromotion` (Keys 2 & 3) | An (T09) |
| `sort_search.cpp` | `sortProducts`, `findProduct` (sorting and recursive binary search) | Thy (T10) |
| `checkout.cpp` | `checkout`, `confirm` (Key 4: shopping cart and checkout) | Kha (T11) |

## 2. Data Flow