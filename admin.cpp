#include <iostream> 
#include <fstream>
#include <string>
#include <iomanip>
#include <cstdlib>
using namespace std;

string foodNames[50];
string foodCategories[50];
int foodPrices[50];
int foodStock[50];
int foodCount = 0;

// Reservation function implemented in reservation.cpp
void viewReservations();

void saveFoodData(){
    ofstream file("menu.txt", ios::app );
    for (int i = 0; i<foodCount; i++){
        file << foodNames[i] << "|"
             << foodCategories[i] << "|"
             << foodPrices[i] << "|"
             << foodStock[i] << endl;
    }
    file.close();
}

void loadFoodData(){
    ifstream file("menu.txt");
    if (!file){
        //s  creating a starter menu for the first time program runs
        foodNames[0] = "Burger";
        foodCategories[0] = "FastFood";
        foodPrices[0] = 450;
        foodStock[0] = 20;

        foodNames[1] = "Pizza";
        foodCategories[1] = "FastFood";
        foodPrices[1] = 1200;
        foodStock[1] = 10;

        foodNames[2] = "Fries";
        foodCategories[2] = "Snacks";
        foodPrices[2] = 200;
        foodStock[2] = 30;

        foodNames[3] = "Sandwich";
        foodCategories[3] = "Snacks";
        foodPrices[3] = 350;
        foodStock[3] = 15;

        foodCount = 4;
        saveFoodData();
        return;
    }
    while (foodCount < 50 ){
        string name,category, priceText, stockText;

        if (!getline(file,name, '|')){
            break; }
        if (!getline(file,category,'|')) break;
        if (!getline(file, priceText,'|' )) break;
        if (!getline(file,stockText)) break;

        foodNames[foodCount] = name;
        foodCategories[foodCount] = category;
        foodPrices[foodCount] = stoi(priceText);
        foodStock[foodCount] = stoi(stockText);
        foodCount++;
    }
    file.close();
}
// Declaring function which display inventory 
void displayInventory(){
    cout << "\n ------- Inventory --------"<<endl;
    cout << left << setw(5) << "No."
    << setw(22) << "Food"
    << setw(16) << "Category"
    << setw(12) << "Price"
    << "Stock"<<endl;
    for ( int i = 0; i<foodCount; i++){
        cout << left << setw(5) << i+1
             << setw(22) << foodNames[i]
             << setw(16) << foodCategories[i]
             << setw(12) << foodPrices[i]
             << foodStock[i];
        if (foodStock[i] <= 5){
            cout<<" ** LOW STOCK ** ";
        }
        cout<<endl;
    }
}
// Update food price using a pointer
void changePrice(int *price, int newPrice) {
    *price = newPrice;
}
// declaring function of adding food in the inventory 
void addFood(){
    if (foodCount >= 50){
        cout<<" Food menu is full."<<endl;
        return;
    }
    cin.ignore();
    cout<<" Enter food name: ";
    getline(cin, foodNames[foodCount]);
    
    cout << " Enter category: ";
    getline(cin, foodCategories[foodCount]);

    cout << " Enter price: ";
    cin >> foodPrices[foodCount];
    cout << " Enter stock quantity: ";
    cin >> foodStock[foodCount];

    if (foodPrices[foodCount] < 0 || foodStock[foodCount] < 0){
        cout << " Price and stock cannot be negative. Food was not added. " << endl;
        return;
    }

    foodCount++;
    saveFoodData();
    cout << " Food item added sunccessfully. "<<endl;
}

// Declaring function which will update the price the price of product
void updatePrice (){
    displayInventory();
    int number, newPrice;
    cout << "Enter food number : ";
    cin >> number;
     if (number < 1 || number > foodCount){
        cout << " Invalid food number. "<<endl;
        return;
     }

    cout << "Enter new price: ";
    cin >> newPrice;

    if (newPrice < 0){
        cout<<" Price cannot be negative. "<<endl;
        return;
    }

    changePrice(&foodPrices[number - 1], newPrice);
    saveFoodData();
    cout<< " Price updated successfully. "<<endl;
}

// Declaring function which will be able to add stocks.
void addStock() {
    displayInventory();

    int number, quantity;
    cout << "Enter food number: ";
    cin >> number;

    if (number < 1 || number > foodCount) {
        cout << "Invalid food number."<<endl;
        return;
    }
    cout << "Enter quantity to add: ";
    cin >> quantity;
    if (quantity <= 0) {
        cout << "Quantity must be greater than zero."<<endl;
        return;
    }
    foodStock[number - 1] += quantity;
    saveFoodData();
    cout << "Stock updated successfully."<<endl;
}

void viewOrderHistory() {
    ifstream file("order_history.txt");

    if (!file) {
        cout << "No order history is available yet."<<endl;
        return;
    }
    cout << "\n------------ ORDER HISTORY ------------\n";
    string line;

    while (getline(file, line)) {
        cout << line << endl; 
    }
    file.close();
}
void adminPanel() {
    // Change this password before submitting your project.
    const string ADMIN_PASSWORD = "1234";
    string enteredPassword;
    bool accessGranted = false;

    cout << "\n========== ADMIN LOGIN ==========\n";
    for (int attempt = 1; attempt <= 3; attempt++) {
        cout << "Enter admin password: ";
        cin >> enteredPassword;

        if (enteredPassword == ADMIN_PASSWORD) {
            accessGranted = true;
            break;
        }
        cout << "Incorrect password. Attempts remaining: " << 3 - attempt << endl;
    }
    if (!accessGranted) {
        cout << "Access denied. Returning to main menu."<<endl;
        return;
    }
    cout << "Login successful. Welcome, Admin!"<<endl;
    int choice;
    do {
        cout << "\n=============== ADMIN PANEL ===============\n";
        cout << "1. View Inventory "<<endl;
        cout << "2. Add New Food "<<endl;
        cout << "3. Update Food Price"<<endl;
        cout << "4. Add Stock "<<endl;
        cout << "5. View Order History "<<endl;
        cout << "6. View Reservations "<<endl;
        cout << "0. Back to Main Menu "<<endl;
        cout << "Enter your choice: ";
        cin >> choice;

     switch (choice) {
         case 1:
            displayInventory();
            break;
         case 2:
            addFood();
            break;
         case 3:
            updatePrice();
            break;
         case 4:
            addStock();
            break;
         case 5:
            viewOrderHistory();
            break;
         case 6:
            viewReservations();
            break;
         case 0:
             break;
            default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}