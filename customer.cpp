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
