RESTROPRO - METHOD 1 (WITHOUT A HEADER FILE)

FILES
-----
main.cpp
customer.cpp
reservation.cpp
admin.cpp
menu.txt
reservations.txt
receipts.txt
order_history.txt

IMPORTANT
---------
1. Do not create or include RestroPro.h for this version.
2. Do not #include one .cpp file inside another .cpp file.
3. Only main.cpp contains int main().
4. Function prototypes are written manually in the .cpp file that calls them.
5. Shared food arrays are defined once in admin.cpp. Other files use extern declarations.
6. The program creates menu.txt with starter food items if it does not exist.
7. reservations.txt, receipts.txt, and order_history.txt are created as needed.

COMPILE
-------
g++ main.cpp customer.cpp reservation.cpp admin.cpp -o RestroPro

RUN IN POWERSHELL
-----------------
.\RestroPro.exe

MENU.TXT FORMAT
---------------
FoodName|Category|Price|Stock

RESERVATIONS.TXT FORMAT
----------------------
ID Name|Phone|Date|Time|Guests Table Status

NOTES
-----
- This is a beginner-level console project.
- Reservation availability is checked for the same table, date, and time entered.
- Enter dates and times consistently, for example 10-12-2026 and 7:00PM.
- This version does not include a real payment gateway or admin password.


VALIDATION ADDED
----------------
Reservation date:
- Format: DD-MM-YYYY
- Must be a real calendar date (including leap-year checking).
- Year must be 2026 or later.

Reservation time:
- 24-hour format: HH:MM
- Valid range: 00:00 to 23:59.
- Examples: 09:05, 14:30, 23:59.

Mobile number:
- Pakistani mobile format: 03XXXXXXXXX
- Exactly 11 digits and must start with 03.

ADMIN PASSWORD
--------------
Default classroom-demo password: 1234
The admin panel allows up to 3 attempts.
Change ADMIN_PASSWORD in admin.cpp before sharing/submitting.
This is a simple plaintext classroom demonstration, not secure authentication.
