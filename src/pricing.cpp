// pricing.cpp - T02 (Thu): core pricing functions
#include "smartretail.h"

// Pick the best promotion for one product and one quantity.
// A promotion qualifies when it is for this product and quantity >= minQuantity.
// Among qualifying promotions, the highest discountPercent wins.
// Returns the index of that promotion in the vector, or -1 if none qualifies.
int bestPromotion(const vector<Promotion>& promotions, const string& productId,
                  int quantity) {
    int best = -1;
    for (int i = 0; i < (int)promotions.size(); i++) {
        if (promotions[i].productId != productId) continue;
        if (quantity < promotions[i].minQuantity) continue;
        if (best == -1 ||
            promotions[i].discountPercent > promotions[best].discountPercent) {
            best = i;
        }
    }
    return best;
}

// Final price = price x quantity x (100 - discountPercent) / 100, in long long.
// Multiply first, divide last, so no part is lost before the end.
long long finalPrice(long long price, int quantity, int discountPercent) {
    return price * quantity * (100 - discountPercent) / 100;
}
