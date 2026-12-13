#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

void customerPanel();
void reservationPanel();
void adminPanel();
void loadFoodData();
void saveFoodData();
void loadReservationData();

int main() {
    int choice;

    loadFoodData();
    loadReservationData();
    do {
     system("cls");
    cout << "\n========== RESTROPRO ==========\n";
    cout << "1. Customer Panel"<<endl;
    cout << "2. Table Reservation "<<endl;
    cout << "3. Admin Panel "<<endl;
    cout << "0. Exit "<<endl;
    cout << "Enter your choice: ";
    cin >> choice;

    switch (choice) {
    case 1:
        customerPanel();
       break;
    case 2:
        reservationPanel();
        break;
    case 3:
        adminPanel();
        break;
    case 0:
        cout << "Thank you for using RestroPro! " <<endl;
        break;
        default:
        cout << "Invalid choice. Try again." <<endl;
        }
    } while (choice != 0);

    return 0;
}
