
// Complete code of Project of Project 
void loadReservations(){

ifstream file("reseravtions.txt");
if (!file)
    return;
while(reservationsCounts < MAX_RESERVATIONS){
    int i = reservationCount;
     if (!(file >> reservationID[i]))
            break;
        file.ignore(numeric_limits<streamsize>::max(), '|');
        getline(file, customerNames[i], '|');
        getline(file, phones[i], '|');
        if (!(file >> tableNumbers[i]))
            break;

        file.ignore(numeric_limits<streamsize>::max(), '|');
        
        if (!(file >> guests[i]))
            break;

        file.ignore(numeric_limits<streamsize>::max(), '|');

        getline(file, dates[i], '|');
        getline(file, times[i], '|');
        getline(file, statuses[i]);

        nextID = max(nextID, reservationID[i] + 1);

        reservationCount++;
    }
    file.close();
}