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
