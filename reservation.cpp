#include <iostream>
#include <fstream>
#include <string>
using namespace std;

const int MAX_RESERVATIONS = 100;

string reservationNames[MAX_RESERVATIONS];
string reservationPhones[MAX_RESERVATIONS];
string reservationDates[MAX_RESERVATIONS];
string reservationTimes[MAX_RESERVATIONS];
int reservationGuests[MAX_RESERVATIONS];
int reservationTables[MAX_RESERVATIONS];
int reservationIDs[MAX_RESERVATIONS];
string reservationStatus[MAX_RESERVATIONS];

int reservationCount = 0;

// Check whether a string contains only digits.
bool containsOnlyDigits(string value) {
    if (value.length() == 0) {
        return false;
    }

    for (int i = 0; i < (int)value.length(); i++) {
        if (value[i] < '0' || value[i] > '9') {
            return false;
        }
    }
    return true;
}

// Validate DD-MM-YYYY and require year >= 2026.
bool isValidDate(string date) {
    if (date.length() != 10 || date[2] != '-' || date[5] != '-') {
        return false;
    }

    string dayText = date.substr(0, 2);
    string monthText = date.substr(3, 2);
    string yearText = date.substr(6, 4);

    if (!containsOnlyDigits(dayText) ||
        !containsOnlyDigits(monthText) ||
        !containsOnlyDigits(yearText)) {
        return false;
    }

    int day = stoi(dayText);
    int month = stoi(monthText);
    int year = stoi(yearText);

    if (year < 2026 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    int daysInMonth[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    // Leap year: divisible by 400, or divisible by 4 but not 100.
    bool leapYear = (year % 400 == 0) ||
                    (year % 4 == 0 && year % 100 != 0);

    if (leapYear) {
        daysInMonth[1] = 29;
    }

    return day <= daysInMonth[month - 1];
}

// Validate 24-hour HH:MM (00:00 through 23:59).
bool isValidTime(string time) {
    if (time.length() != 5 || time[2] != ':') {
        return false;
    }

    string hourText = time.substr(0, 2);
    string minuteText = time.substr(3, 2);

    if (!containsOnlyDigits(hourText) ||
        !containsOnlyDigits(minuteText)) {
        return false;
    }

    int hour = stoi(hourText);
    int minute = stoi(minuteText);

    return hour >= 0 && hour <= 23 &&
           minute >= 0 && minute <= 59;
}

// Pakistani mobile number: 11 digits, beginning with 03.
bool isValidMobile(string phone) {
    return phone.length() == 11 &&
           phone[0] == '0' &&
           phone[1] == '3' &&
           containsOnlyDigits(phone);
}

void loadReservationData() {
    reservationCount = 0;
    ifstream file("reservations.txt");

    if (!file) {
        return;
    }

    while (reservationCount < MAX_RESERVATIONS) {
        int id, guests, table;
        string name, phone, date, time, status;

        if (!(file >> id)) {
            break;
        }

        file.ignore();
        getline(file, name, '|');
        getline(file, phone, '|');
        getline(file, date, '|');
        getline(file, time, '|');

        if (!(file >> guests)) break;
        file.ignore();
        if (!(file >> table)) break;
        file.ignore();
        getline(file, status);

        reservationIDs[reservationCount] = id;
        reservationNames[reservationCount] = name;
        reservationPhones[reservationCount] = phone;
        reservationDates[reservationCount] = date;
        reservationTimes[reservationCount] = time;
        reservationGuests[reservationCount] = guests;
        reservationTables[reservationCount] = table;
        reservationStatus[reservationCount] = status;
        reservationCount++;
    }

    file.close();
}

void saveReservationData() {
    ofstream file("reservations.txt");

    for (int i = 0; i < reservationCount; i++) {
        file << reservationIDs[i] << " "
             << reservationNames[i] << "|"
             << reservationPhones[i] << "|"
             << reservationDates[i] << "|"
             << reservationTimes[i] << "|"
             << reservationGuests[i] << " "
             << reservationTables[i] << " "
             << reservationStatus[i] << "\n";
    }

    file.close();
}

bool isTableAvailable(int table, string date, string time) {
    for (int i = 0; i < reservationCount; i++) {
        if (reservationTables[i] == table &&
            reservationDates[i] == date &&
            reservationTimes[i] == time &&
            reservationStatus[i] == "Active") {
            return false;
        }
    }
    return true;
}

void makeReservation() {
    if (reservationCount >= MAX_RESERVATIONS) {
        cout << "Reservation limit reached.\n";
        return;
    }

    string name, phone, date, time;
    int guests, table;

    cin.ignore();

    cout << "Enter customer name: ";
    getline(cin, name);

    cout << "Enter Pakistani mobile number (03XXXXXXXXX): ";
    getline(cin, phone);

    if (!isValidMobile(phone)) {
        cout << "Invalid mobile number. Enter exactly 11 digits starting with 03.\n";
        return;
    }

    cout << "Enter date (DD-MM-YYYY, year 2026 or later): ";
    getline(cin, date);

    if (!isValidDate(date)) {
        cout << "Invalid date. Use DD-MM-YYYY, a real calendar date, and year 2026 or later.\n";
        return;
    }

    cout << "Enter time in 24-hour format (HH:MM, e.g. 19:30): ";
    getline(cin, time);

    if (!isValidTime(time)) {
        cout << "Invalid time. Use 00:00 to 23:59 in HH:MM format.\n";
        return;
    }

    cout << "Enter number of guests: ";
    cin >> guests;

    if (guests <= 0) {
        cout << "Number of guests must be greater than zero.\n";
        return;
    }

    cout << "Available tables are numbered 1 to 10.\n";
    cout << "Choose table number: ";
    cin >> table;

    if (table < 1 || table > 10) {
        cout << "Invalid table number.\n";
        return;
    }

    if (!isTableAvailable(table, date, time)) {
        cout << "This table is already reserved for that date and time.\n";
        return;
    }

    int newID = 1001;
    for (int i = 0; i < reservationCount; i++) {
        if (reservationIDs[i] >= newID) {
            newID = reservationIDs[i] + 1;
        }
    }

    reservationIDs[reservationCount] = newID;
    reservationNames[reservationCount] = name;
    reservationPhones[reservationCount] = phone;
    reservationDates[reservationCount] = date;
    reservationTimes[reservationCount] = time;
    reservationGuests[reservationCount] = guests;
    reservationTables[reservationCount] = table;
    reservationStatus[reservationCount] = "Active";
    reservationCount++;

    saveReservationData();

    cout << "\nReservation confirmed!\n";
    cout << "Your reservation ID is: " << newID << "\n";
}

void viewReservations() {
    if (reservationCount == 0) {
        cout << "No reservations found.\n";
        return;
    }

    cout << "\n------------- RESERVATIONS -------------\n";
    for (int i = 0; i < reservationCount; i++) {
        cout << "ID: " << reservationIDs[i]
             << " | Name: " << reservationNames[i]
             << " | Phone: " << reservationPhones[i]
             << " | Date: " << reservationDates[i]
             << " | Time: " << reservationTimes[i]
             << " | Guests: " << reservationGuests[i]
             << " | Table: " << reservationTables[i]
             << " | Status: " << reservationStatus[i] << "\n";
    }
}

void cancelReservation() {
    int id;
    cout << "Enter reservation ID to cancel: ";
    cin >> id;

    for (int i = 0; i < reservationCount; i++) {
        if (reservationIDs[i] == id &&
            reservationStatus[i] == "Active") {
            reservationStatus[i] = "Cancelled";
            saveReservationData();
            cout << "Reservation cancelled successfully.\n";
            return;
        }
    }

    cout << "Active reservation with that ID was not found.\n";
}

void reservationPanel() {
    int choice;

    do {
        cout << "\n========== RESERVATION PANEL ==========\n";
        cout << "1. Make Reservation\n";
        cout << "2. View Reservations\n";
        cout << "3. Cancel Reservation\n";
        cout << "0. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                makeReservation();
                break;
            case 2:
                viewReservations();
                break;
            case 3:
                cancelReservation();
                break;
            case 0:
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);
}
