#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

// Shared data is defined exactly once in main.cpp
extern string foodNames[50];
extern string foodCategories[50];
extern int foodPrices[50];
extern int foodStock[50];
extern int foodCount;

// Function implemented in admin.cpp
void saveFoodData();

// Recursive function: adds the price x quantity for every cart row
int calculateSubtotal(int cart[][2], int row, int count) {
    if (row == count) {
        return 0;
    }

    int foodIndex = cart[row][0];
    int quantity = cart[row][1];

    return (foodPrices[foodIndex] * quantity)
           + calculateSubtotal(cart, row + 1, count);
}
// Reduce food stock using a pointer
void reduceStock(int *stock, int quantity) {
    *stock = *stock - quantity;
}

void displayCustomerMenu() {
    cout << "\n--------------- FOOD MENU ---------------\n";
    cout << left << setw(5) << "No."
         << setw(22) << "Food"
         << setw(16) << "Category"
         << setw(12) << "Price"
         << "Stock\n";

    for (int i = 0; i < foodCount; i++) {
        cout << left << setw(5) << i + 1
             << setw(22) << foodNames[i]
             << setw(16) << foodCategories[i]
             << setw(12) << foodPrices[i]
             << foodStock[i] << "\n";
    }
}
void placeOrder() {
    if (foodCount == 0) {
        cout << "The menu is empty. Please contact the admin."<<endl;
        return;
    }

    // Each row stores: food  index and quantity.
    int cart[50][2];
    int cartCount = 0;
    int choice, quantity;

    while (true) {
        displayCustomerMenu();
        cout << "\nEnter food number (0 to finish adding items): ";
        cin >> choice;

        if (choice == 0) {
            break;
        }

        if (choice < 1 || choice > foodCount) {
            cout << "Invalid food number."<<endl;
            continue;
        }

        int index = choice - 1;

        if (foodStock[index] <= 0) {
            cout << "Sorry, this item is out of stock."<<endl;
            continue;
        }
        cout << "Enter quantity: ";
        cin >> quantity;

        if (quantity <= 0) {
            cout << "Quantity must be greater than zero."<<endl;
            continue;
        }
        // here it checks whether this food item is already in the cart
        int existingRow = -1;
        for (int i = 0; i < cartCount; i++) {
            if (cart[i][0] == index) {
                existingRow = i;
                break;
            }
        }

        int alreadyInCart = 0;
        if (existingRow != -1) {
            alreadyInCart = cart[existingRow][1];
        }

        if (alreadyInCart + quantity > foodStock[index]) {
            cout << "Not enough stock. Available: "
                 << foodStock[index] - alreadyInCart <<endl;
            continue;
        }

        if (existingRow != -1) {
            cart[existingRow][1] += quantity;
        } else {
            cart[cartCount][0] = index;
            cart[cartCount][1] = quantity;
            cartCount++;
        }

        cout << "Item added to cart."<<endl;
    }

    if (cartCount == 0) {
        cout << "Your cart is empty. No order placed."<<endl;
        return;
    }

    int subtotal = calculateSubtotal(cart, 0, cartCount);
    int discount = 0;

    if (subtotal >= 1000) {
        discount = subtotal * 10 / 100;
    }

    int finalBill = subtotal - discount;

    cout << "\n=============== YOUR CART ===============\n";
    for (int i = 0; i < cartCount; i++) {
        int index = cart[i][0];
        int qty = cart[i][1];

        cout << foodNames[index] << " x " << qty
             << " = Rs. " << foodPrices[index] * qty <<endl;
    }

    cout << "Subtotal: Rs. " << subtotal <<endl;
    cout << "Discount: Rs. " << discount <<endl;
    cout << "Final bill: Rs. " << finalBill <<endl;

    char confirm;
    cout << "Confirm order? (y/n): ";
    cin >> confirm;

    if (confirm != 'y' && confirm != 'Y') {
        cout << "Order cancelled. Stock was not changed."<<endl;
        return;
    }

    // Reduces stock only after the customer confirms the order
    for (int i = 0; i < cartCount; i++) {
        int index = cart[i][0];
        foodStock[index] -= cart[i][1];
    }
    // Reduces stock using pointers after order confirmation
for (int i = 0; i < cartCount; i++) {
    int index = cart[i][0];

    reduceStock(&foodStock[index], cart[i][1]);
}
    saveFoodData();

    //  for Save receipt
    ofstream receipt("receipts.txt", ios::app);
    receipt << "========== RESTROPRO RECEIPT =========="<<endl;
    for (int i = 0; i < cartCount; i++) {
        int index = cart[i][0];
        int qty = cart[i][1];

        receipt << foodNames[index] << " x " << qty
                << " = Rs. " << foodPrices[index] * qty <<endl;
    }
    receipt << "Subtotal: Rs. " << subtotal <<endl;
    receipt << "Discount: Rs. " << discount <<endl;
    receipt << "Final Bill: Rs. " << finalBill <<endl;
    receipt << "=======================================\n\n";
    receipt.close();

    // Save a simple order-history record
    ofstream history("order_history.txt", ios::app);
    history << "Order | Items: ";
    for (int i = 0; i < cartCount; i++) {
        int index = cart[i][0];
        history << foodNames[index] << " x " << cart[i][1];
        if (i < cartCount - 1) {
            history << ", ";
        }
    }
    history << " | Subtotal: " << subtotal
            << " | Discount: " << discount
            << " | Final: " << finalBill <<endl;
    history.close();

    cout << "\nOrder placed successfully!\n";
    cout << "Receipt saved in receipts.txt"<<endl;
}

void customerPanel() {
    int choice;

    do {
        cout << "\n========== CUSTOMER PANEL ==========\n";
        cout << "1. View Food Menu"<<endl;
        cout << "2. Place Food Order"<<endl;
        cout << "0. Back to Main Menu"<<endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                displayCustomerMenu();
                break;
            case 2:
                placeOrder();
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice."<<endl;
        }
    } while (choice != 0);
}
