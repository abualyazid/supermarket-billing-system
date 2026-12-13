# Supermarket Billing System

A console supermarket billing program written in C++ for a first-year Computers and Information project at TNU.

## What it does

The program runs a small shop in the terminal. It shows a list of five products with prices in EGP, lets you put items in a cart and take them out again, search for a product by name or number, apply a discount code, and print a receipt at checkout. The receipt shows the subtotal, any discount, 5% tax and the total.

## Build and run

```
g++ main.cpp -o billing
./billing
```

The program needs no external libraries. It only uses `iostream` and `string`.

## Input validation

Every number the program reads goes through one helper, `readInt()`. It reads the input as a string and accepts digits only, so input like `2.5` or `abc` is rejected instead of breaking the input stream. It also stops once the value passes 1000, which keeps the number inside a safe range. A rejected read returns -1, and the calling function clears the input buffer and prints an error message instead of carrying on with bad data.

The program also checks the meaning of the number after reading it: the product number has to be between 1 and 5, a quantity has to be positive, and you cannot remove more items than the cart holds.

## Features

- Product list with prices in EGP
- Add to cart with a quantity
- Remove from cart, with a check on how many are actually in the cart
- View the cart with line totals and a running subtotal
- Search by product name or by number
- Discount code `SAVE10` for 10% off, and `NONE` to remove it
- Checkout receipt with subtotal, discount, 5% tax and total, then the cart clears
- Menu loop that keeps running until you choose Exit

## Team and contributions

Team Sync 4, Faculty of Computers and Information, TNU, December 2026.

- Mohamed Ahmed, team lead: split the work, wrote the main loop and the input reader (readInt), and prepared the test cases.
- Gehad Eid: searchProduct.
- Zeyad Shalsh: displayProducts, addToCart, removeFromCart.
- Jena Ahmed: applyDiscount, printReceipt.

## Presentation
The project slide deck is attached to the [v1.0.0 release](https://github.com/abualyazid/supermarket-billing-system/releases/tag/v1.0.0).
