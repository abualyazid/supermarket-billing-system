#include <iostream>
#include <string>
using namespace std;

const string names[5] = { "Bread", "Milk", "Rice", "Juice", "Eggs" };
const double prices[5] = { 10, 25, 40, 20, 30 };
int cart[5] = { 0, 0, 0, 0, 0 };
bool hasDiscount = false;
// Function display menu options
void showMenu() {
    cout << "\n1. Display Products" << endl;
    cout << "2. Add to Cart" << endl;
    cout << "3. Remove from Cart" << endl;
    cout << "4. View Cart" << endl;
    cout << "5. Search Product" << endl;
    cout << "6. Apply Discount Code" << endl;
    cout << "7. Checkout and Print Receipt" << endl;
    cout << "8. Exit" << endl;
}
// Function to display products
void displayProducts() {
    cout << "\n*** PRODUCTS ***" << endl;
    for (int i = 0; i < 5; i++) cout << i + 1 << ". " << names[i] << "  " << prices[i] << " EGP" << endl;
}
// Function to search for a product by name or number
void searchProduct() {
    string input;

    cout << "Enter Product Name Or Number: ";
    cin.ignore(1000, '\n');
    getline(cin, input);

    for (int i = 0; i < 5; i++) {
        if (input == names[i] || input == to_string(i + 1)) {
            cout << names[i] << "  Price: " << prices[i] << " EGP" << endl;
            return;
        }
    }

    cout << "Not found" << endl;
}
// Digits only, so 2.5 is rejected (Method 3). Returns -1 if invalid
int readInt() {
    string input;
    if (!(cin >> input)) return -1;

    int value = 0;
    int length = input.length();
    for (int i = 0; i < length; i++) {
        if (input[i] < '0' || input[i] > '9') return -1;
        value = value * 10 + (input[i] - '0');
        if (value > 1000) return -1; // max number, stops overflow
    }
    return value;
}
// Function to add products to the cart
void addToCart() {
    int id, q;
    cout << "Product number (1-5): ";
    id = readInt();
    if (id == -1) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "[X] Invalid input" << endl;
        return;
    }
    if (id < 1 || id > 5) {
        cout << "[X] Invalid product number" << endl;
        return;
    }

    cout << "Quantity: ";
    q = readInt();
    if (q == -1) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "[X] Invalid input" << endl;
        return;
    }
    if (q <= 0) {
        cout << "[X] Quantity must be positive" << endl;
        return;
    }

    cart[id - 1] += q;
    cout << "[OK] Added " << names[id - 1] << " x" << q << endl;
}
// Function to remove products from the cart
void removeFromCart() {
    int id, q;
    cout << "Product number (1-5): ";
    id = readInt();
    if (id == -1) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "[X] Invalid input" << endl;
        return;
    }
    if (id < 1 || id > 5) {
        cout << "[X] Invalid product number" << endl;
        return;
    }

    cout << "Quantity to remove: ";
    q = readInt();
    if (q == -1) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "[X] Invalid input" << endl;
        return;
    }
    if (q <= 0) {
        cout << "[X] Quantity must be positive" << endl;
        return;
    }

    int i = id - 1;
    if (cart[i] == 0) {
        cout << "[X] Product not in cart" << endl;
        return;
    }
    if (q > cart[i]) {
        cout << "[X] Cannot remove more than " << cart[i] << endl;
        return;
    }
    cart[i] -= q;
    cout << "[OK] Removed " << names[i] << " x" << q << " (Remaining: " << cart[i] << ")" << endl;
}

double calculateSubtotal(); // defined below
// Function to view the contents of the cart
void viewCart() {
    bool empty = true;
    cout << "\n*** YOUR CART ***" << endl;
    for (int i = 0; i < 5; i++) {
        if (cart[i] > 0) {
            empty = false;
            cout << names[i] << " x" << cart[i] << "  Total = " << prices[i] * cart[i] << " EGP" << endl;
        }
    }
    if (empty) cout << "Cart is empty" << endl;
    else cout << "Subtotal: " << calculateSubtotal() << " EGP" << endl;
}
// Function to apply a discount code
void applyDiscount() {
    string code;
    cout << "Enter discount code: ";
    cin >> code;
    if (code == "SAVE10") {
        hasDiscount = true;
        cout << "10% discount applied!" << endl;
    }
    else if (code == "NONE") {
        hasDiscount = false;
        cout << "Discount removed." << endl;
    }
    else {
        cout << "Invalid discount code!" << endl;
    }
}
// Function to calculate the subtotal of the cart
double calculateSubtotal() {
    double subtotal = 0.0;
    for (int i = 0; i < 5; i++) {
        subtotal += prices[i] * cart[i];
    }
    return subtotal;
}
// Helper: returns the subtotal after the discount
double getDiscountedSubtotal(double subtotal) {
    if (hasDiscount) return subtotal * 0.90;
    return subtotal;
}
// Function to print the receipt and clear the cart
void printReceipt() {
    bool isEmpty = true;
    for (int i = 0; i < 5; i++) {
        if (cart[i] > 0) {
            isEmpty = false;
            break;
        }
    }
    if (isEmpty) {
        cout << "Cart is empty! No receipt to print.\n";
    }
    else {
        cout << "\n--- RECEIPT ---\n";

        for (int i = 0; i < 5; i++) {
            if (cart[i] > 0) {
                cout << names[i] << " x" << cart[i] << " = " << prices[i] * cart[i] << " EGP " << endl;
            }
        }
        double subtotal = calculateSubtotal();
        double discountAmount = hasDiscount ? (subtotal * 0.10) : 0.0;
        double afterDiscount = getDiscountedSubtotal(subtotal);
        double tax = afterDiscount * 0.05;
        double total = afterDiscount + tax;

        cout << "-----------------" << endl;
        cout << "Subtotal: " << subtotal << " EGP" << endl;
        cout << "Discount: -" << discountAmount << " EGP" << endl;
        cout << "Tax (5%): +" << tax << " EGP" << endl;
        cout << "TOTAL: " << total << " EGP" << endl;
        cout << "-----------------" << endl;

        for (int i = 0; i < 5; i++) {
            cart[i] = 0;
        }
        hasDiscount = false;
        cout << "Cart cleared." << endl;
    }
}
// Main function to run the program
int main() {
    int choice;
    do {
        showMenu();
        cout << "Choice: ";
        choice = readInt();
        if (choice == -1) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "[X] Invalid input" << endl;
            continue;
        }

        switch (choice) {
            case 1: displayProducts(); break;
            case 2: addToCart(); break;
            case 3: removeFromCart(); break;
            case 4: viewCart(); break;
            case 5: searchProduct(); break;
            case 6: applyDiscount(); break;
            case 7: printReceipt(); break;
            case 8: cout << "Goodbye!" << endl; break;
            default: cout << "[X] Invalid choice" << endl;
        }
    } while (choice != 8);
    return 0;
}
