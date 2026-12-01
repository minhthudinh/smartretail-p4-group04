# SmartRetail P4 -- Architecture (draft, M2)

## 1. Các file trong src/

| File | Làm gì | Phụ trách |
|---|---|---|
| `smartretail.h` | Khai báo 3 struct và prototype của mọi hàm | Thư (không ai khác sửa) |
| `main.cpp` | Nhận tham số folder + storeId, gọi các hàm đọc, chạy menu | Thư (T03) |
| `utils.cpp` | `splitLine`, `toInt`, `toLower`, `formatMoney` | An (T04) |
| `load_data.cpp` | `loadProducts`, `loadInventory` | Thy (T05) |
| `load_promotions.cpp` | `loadPromotions` (kiểm tra và bỏ dòng lỗi) | Kha (T07) |
| `pricing.cpp` | `bestPromotion`, `finalPrice` | Thư (T02) |

## 2. Luồng dữ liệu

```
products.csv ----> loadProducts ----> vector<Product> ------+
inventory.csv ---> loadInventory --> vector<Inventory> -----+--> vòng lặp menu --> hàm của phím 1-4
promotions.csv --> loadPromotions -> vector<Promotion> -----+
                   (cần vector<Product> để kiểm tra product_id)
```

Thứ tự gọi trong `main()`: `loadProducts` → `loadInventory` → `loadPromotions`.
Mọi hàm đọc file đều dùng `splitLine` và `toInt` của `utils.cpp`.

## 3. Ba struct

**Product** -- một sản phẩm trong `products.csv`
- `productId`: mã sản phẩm (ví dụ P001)
- `name`, `category`, `brand`: tên, nhóm hàng, thương hiệu
- `price` (`long long`): giá gốc, đơn vị đồng
- `rating` (`double`): điểm đánh giá, ví dụ 4.7

**Inventory** -- tồn kho một sản phẩm tại một cửa hàng
- `storeId`: mã cửa hàng (ví dụ S001)
- `productId`: sản phẩm tương ứng
- `stock` (`int`): số lượng còn trong kho

**Promotion** -- một khuyến mãi
- `promoId`: mã khuyến mãi (ví dụ PR001)
- `productId`: sản phẩm được giảm giá
- `discountPercent` (`int`): phần trăm giảm, 0 đến 100
- `minQuantity` (`int`): số lượng mua tối thiểu để được áp dụng, từ 1

## 4. Xử lý lỗi

| Tình huống | Cách xử lý |
|---|---|
| Thiếu file CSV / sai thư mục | Hàm đọc in `Error: cannot open <path>` ra `cerr`, trả về `false`; `main` kết thúc với `return 1`, không crash |
| Dòng lỗi trong CSV (sai số cột, không phải số, số âm, giảm giá ngoài 0-100, `min_quantity` < 1, khuyến mãi trỏ tới sản phẩm không tồn tại) | In `Warning: <file> line <n> skipped (<lý do>)` ra `cerr`, bỏ dòng đó, đọc tiếp |
| Dòng trống | Bỏ qua, không cảnh báo |
| File chỉ có header (0 dòng hợp lệ) | Trả về `true` với vector rỗng, không crash |
| Người dùng nhập sai ở menu | In thông báo, hỏi lại; không dùng exception |
| EOF khi đang nhập | Thoát vòng lặp êm, không lặp vô hạn |

## 5. Quy ước chung
- Chỉ dùng hàm, struct, vector, string, `ifstream` + `getline`. Không dùng class, con trỏ, `map/set`, `stoi`, exception, template, lambda, `std::sort`.
- Tiền dùng `long long`.
