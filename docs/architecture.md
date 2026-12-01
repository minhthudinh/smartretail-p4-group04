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

~~~
products.csv ----> loadProducts ----> vector<Product> ------+
inventory.csv ---> loadInventory --> vector<Inventory> -----+--> menu loop --> functions for keys 1–4
promotions.csv --> loadPromotions -> vector<Promotion> -----+
                   (requires vector<Product> to validate product_id)
~~~

Call order in `main()`: `loadProducts` → `loadInventory` → `loadPromotions`.
All file-loading functions rely on `splitLine` and `toInt` from `utils.cpp`.

## 3. Data Structures (Three Structs)

**Product** -- represents one product record in `products.csv`
- `productId`: unique product ID (e.g., `P001`)
- `name`, `category`, `brand`: product name, category, and brand
- `price` (`long long`): unit price in VND
- `rating` (`double`): customer rating (e.g., `4.7`)

**Inventory** -- represents stock of a product at a specific store
- `storeId`: store ID (e.g., `S001`)
- `productId`: corresponding product ID
- `stock` (`int`): available quantity in stock

**Promotion** -- represents a promotional discount rule
- `promoId`: promotion ID (e.g., `PR001`)
- `productId`: target product ID
- `discountPercent` (`int`): discount percentage (`0` to `100`)
- `minQuantity` (`int`): minimum purchase quantity required (`>= 1`)

## 4. Error Handling

| Scenario | Handling Strategy |
|---|---|
| Missing CSV file / invalid folder path | Loader prints `Error: cannot open <path>` to `cerr` and returns `false`; `main` exits gracefully with `return 1` |
| Malformed line in CSV (wrong column count, non-numeric values, negative numbers, discount outside `0–100`, `min_quantity` < 1, promotion referencing a non-existent `product_id`) | Prints `Warning: <file> line <n> skipped (<reason>)` to `cerr`, skips the line, and continues reading |
| Blank line | Ignored silently without warning |
| Header-only CSV file (0 valid data rows) | Returns `true` with an empty vector without crashing |
| Invalid menu input from user | Prints an error message and prompts again; no exceptions used |
| EOF during user input | Exits the input loop cleanly without an infinite loop |

## 5. General Coding Conventions
- Use only standard functions, `struct`, `vector`, `string`, and `ifstream` + `getline`. Do not use classes, pointers, `map`/`set`, `stoi`, exceptions, templates, lambdas, or `std::sort`.
- Store all monetary amounts using `long long`.
