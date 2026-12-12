#include <iostream> 
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;
// Shared food data is defined exactly once in main.cpp 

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
             << foodStock[i] << "\n";
    }
    file.close();
}

void loadFoodData(){
    ifstream file("menu.txt");

    if (!file){
        // create a starter menu the first time the program runs 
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
// Now declaring function of adding food in the inventory 
void addFood(){
    if (foodCount >= 50){
        cout<<" Food menu is full."<<endl;
        return;
    }
    cin.ignore();
    cout<<" Enter food name: ";
    getline(cin, foodNames[foodCount]);
    
    cout << " Enter category (e.g. FastFood, Drinks ): ";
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

// declaring function which update prices of food.
void updatePrice (){
    displayInventory();
    int number, newPrice;
    cout << "Enter food number to update: ";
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

    foodPrices[number - 1] = newPrice;
    saveFoodData();
    cout<< " Price updated successfully. "<<endl;
}
// Declaring function which will update the price the price of product.
void updatePrice() {
    displayInventory();

    int number, newPrice;
    cout << "Enter food number to update: ";
    cin >> number;

    if (number < 1 || number > foodCount) {
        cout << "Invalid food number."<<endl;
    return;
    }

    cout << "Enter new price: ";
    cin >> newPrice;

    if (newPrice < 0) {
        cout << "Price cannot be negative."<<endl;
    return;
    }
    foodPrices[number - 1] = newPrice;
    saveFoodData();
    cout << "Price updated successfully."<<endl;
}
// Declaring function which will be able to add stocks.
void addStock() {
    displayInventory();

    int number, quantity;
    cout << "Enter food number: ";
    cin >> number;

    if (number < 1 || number > foodCount) {
        cout << "Invalid food number.\n";
        return;
    }
    cout << "Enter quantity to add: ";
    cin >> quantity;
    if (quantity <= 0) {
        cout << "Quantity must be greater than zero.\n";
        return;
    }
    foodStock[number - 1] += quantity;
    saveFoodData();
    cout << "Stock updated successfully.\n";
}

void viewOrderHistory() {
    ifstream file("order_history.txt");

    if (!file) {
        cout << "No order history is available yet.\n";
        return;
    }
    cout << "\n------------ ORDER HISTORY ------------\n";
    string line;

    while (getline(file, line)) {
        cout << line << "\n";
    }
    file.close();
}