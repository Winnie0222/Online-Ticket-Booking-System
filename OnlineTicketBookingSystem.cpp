#include <iostream>
#include <iomanip>
#include <vector>
#include <limits>
#include <fstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <regex>
using namespace std;

const double MEMBER_DISCOUNT_RATE = 0.05;

double calculateDiscount(double amount, bool isMember) {
    const double MEMBER_DISCOUNT_RATE = 0.05;  // 5% discount for members
    if (isMember) {
        return amount * MEMBER_DISCOUNT_RATE;
    }
    return 0.0;  // No discount for non-members
}


// Function to handle the login process
void login(string& user) {
    string username, password;
    cout << "Enter staff name: ";
    cin >> username;
    cout << "Enter staff id: ";
    cin >> password;

    // Open the database file for reading
    ifstream input("database.txt");
    string u, p;

    // Flag to indicate if a match is found
    bool found = false;

    // Read username and password from each line
    while (input >> u >> p) {
        if (u == username && p == password) {
            found = true;
            break;
        }
    }
    input.close();

    if (found) {
        cout << "\n<LOGIN SUCCESSFUL>\nWelcome, " << username << "!\n";
        user = username; // Assign the logged-in user's name
    }
    else {
        cout << "\nLOGIN FAILED\nInvalid staff name or staff id\n";
    }
}

// Function to handle the registration process
void registerUser() {
    string username, password;
    cout << "Enter a new staff name: ";
    cin >> username;
    cout << "Enter a new staff id: ";
    cin >> password;

    // Open the database file in append mode (to add new entries)
    ofstream reg("database.txt", ios::app);

    // Write the username and password to the file
    reg << username << ' ' << password << endl;
    reg.close();
    cout << "\nRegistration Successful\n";
}


const int NUM_ROWS = 4;

const int NUM_COLS = 9;
const int NUM_CATEGORIES = 3;
const int NUM_SEATS = NUM_ROWS * NUM_COLS;

string bookedseat = "[X]";
string availableseat = "[ ]";

//represent the availability status of a seat
enum SeatStatus { available, booked };

// Structure to store reservation details (row and column)
struct Reservation {
    int row;
    int col;
};


SeatStatus seats[3][NUM_ROWS * NUM_COLS];
vector<Reservation> reservationsByCategory[3]; // Assuming 3 categories

void initializeSeats() {
    for (int i = 0; i < NUM_CATEGORIES; ++i) {
        for (int j = 0; j < NUM_SEATS; ++j) {
            seats[i][j] = available; // Set all seats to available initially
        }
    }
}


int calculateSeatIndex(int category, int row, int col) {
    return (category - 1) * NUM_ROWS * NUM_COLS + (row - 1) * NUM_COLS + (col - 1);
}



void displaySeats(int category) {
    cout << "\t\t1   2   3   4   5   6   7   8   9" << endl;
    for (int i = 0; i < NUM_ROWS; ++i) {
        cout << "\tRow " << (i + 1) << ": ";
        for (int j = 0; j < NUM_COLS; ++j) {
            int seatIndex = calculateSeatIndex(category, i + 1, j + 1);

            // Access the seat status directly from the enum
            SeatStatus status = seats[category - 1][seatIndex];

            //the seat will be marked if it is reserved successfully
            if (status == booked) {
                cout << "[X] ";
            }
            else {
                cout << "[ ] ";
            }
        }
        cout << endl;
    }
}

int bookSeat(int category, int* rowPtr, int* colPtr) {

    char choice = 'Y';
    int seatBookingCount = 0;

    while (true) {
        string inputRow, inputCol;
        cout << "\nEnter Row & Column (e.g., 1 2 or 0 0 to exit to category selection): ";
        cin >> inputRow >> inputCol;

        // Check if the user wants to exit to category selection
        if (inputRow == "0" || inputCol == "0") {
            cout << "Exiting to category selection..." << endl;
            break;
        }

        try {
            int row = stoi(inputRow);
            int col = stoi(inputCol);

            //display an error message when the number of seats chosen is out of range
            if (row < 1 || row > NUM_ROWS || col < 1 || col > NUM_COLS) {
                cout << "Invalid seat. Please pick a valid seat." << endl;
                continue;
            }

            int seatIndex = calculateSeatIndex(category, row, col);

            //display error message if the seat is booked
            if (seats[category - 1][seatIndex] == booked) {
                cout << "Seat not available. Please choose another seat." << endl;
            }
            else {
                seats[category - 1][seatIndex] = booked;

                Reservation reservation;
                reservation.row = row;
                reservation.col = col;
                reservationsByCategory[category - 1].push_back(reservation);

                seatBookingCount++; // Increment count for booked seat

                *rowPtr = row; // Store row value using pointer
                *colPtr = col; // Store col value using pointer

                displaySeats(category); // Display seats immediately after booking

                cout << "\nDo you want to book another seat? (Y/N): ";
                cin >> choice;

                if (choice == 'N' || choice == 'n') {
                    cout << "Exiting to category selection..." << endl;
                    break;
                }
            }
        }
        catch (const exception& e) {
            cout << "Invalid input. Please enter valid integers for row and column." << endl;
            cin.clear();  // Clear the error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // Discard invalid input
        }
        cout << std::flush; // Flush output to ensure immediate display
    }

    return seatBookingCount; // Return count value
}




int selectCategory() {
    int category;
    cout << "Please choose a categories: " << endl;
    cout << "\n" << setw(17) << "|" << setw(20) << "STAGE" << setw(18) << "|" << endl;

    //CAT 1 and CAT 2 Area
    cout << "\n\t|" << setw(20) << "|" << setw(4) << "|" << setw(4) << "|" << setw(4) << "|" << setw(21) << " | " << endl;
    cout << "\t|" << setw(12) << "CAT 1" << setw(8) << "|" << setw(4) << "|" << setw(4) << "|" << setw(5) << "| " << setw(11) << "CAT 2" << setw(9) << " | " << endl;
    cout << "\t|" << setw(20) << "|" << setw(4) << "|" << setw(4) << "|" << setw(4) << "|" << setw(21) << " | " << endl;

    //Stage middle
    cout << "\n" << setw(17) << "|" << setw(20) << "STAGE" << setw(18) << "|" << endl;

    //CAT 3
    cout << "\n\t|" << setw(52) << "|" << endl;
    cout << "\t|" << setw(52) << "|" << endl;
    cout << "\t|" << setw(26) << "CAT 3" << setw(26) << "|" << endl;
    cout << "\t|" << setw(52) << "|" << endl;
    cout << "\t|" << setw(52) << "|" << endl;



    cout << "\n\t=====================================================" << endl;
    cout << "             Here's is the price of each category             " << endl;
    cout << "\t=====================================================" << endl;
    cout << setw(23) << "Category" << setw(10) << "|" << setw(17) << "Price (RM)" << endl;
    cout << "\t-----------------------------------------------------" << endl;
    cout << setw(20) << "1" << setw(13) << "|" << setw(13) << "1888" << endl;
    cout << setw(20) << "2" << setw(13) << "|" << setw(13) << "1888" << endl;
    cout << setw(20) << "3" << setw(13) << "|" << setw(13) << "1388" << endl;
   

    cout << "Please choose a category (1-3): ";
    cin >> category;

    if (category < 1 || category > 3)
    {
        cout << "Invalid category, please enter again: ";
        cin >> category;
    }

    return category;
}

bool bookAnotherSeat() {
    char choice;
    cout << "\nDo you want to book another seat in this category? (Y/N): ";
    cin >> choice;
    return (choice == 'Y' || choice == 'y');
}

bool bookAnotherCategory() {
    char choice;
    cout << "\nDo you want to book in another category? (Y/N): ";
    cin >> choice;
    return (choice == 'Y' || choice == 'y');
}

double getCategoryPrice(int category) {
    // Define prices for each category (you can adjust these as needed)
    switch (category) {
    case 1:
        return 1888.0; // Price for category 1
    case 2:
        return 1888.0;  // Price for category 2
    case 3:
        return 1388.0;  // Price for category 3
    default:
        return 0.0;   // Return 0 for unknown categories or handle appropriately
    }
}

struct CategoryBooking {
    int category;
    int quantity;
    double price;
    double amount;
};


const int CASH = 1;
const int DEBIT_CREDIT_CARD = 2;
const int TOUCH_AND_GO = 3;

bool isValidCardHolderName(const string& name) {
    // Validation logic for card holder name
    return !name.empty() && all_of(name.begin(), name.end(), ::isalpha);
}

bool isValidExpirationDate(int month, int year) {
    // Validation logic for expiration date
    return (year > 2023) && (year == 2023 && month >= 1 && month <= 12);
}

bool isValidCVV(int cvv) {
    // Validation logic for CVV
    return cvv >= 100 && cvv <= 999;
}

double paymentProcess(int chosenOption) {
    double subtotal = 0.0;
    bool isValidCardHolderName(const string & name);
    bool isValidExpirationDate(int month, int year);
    bool isValidCVV(int cvv);

    double amountPaid = 0.0;
    string paymentMode;

    switch (chosenOption) {
    case CASH:
        paymentMode = "Cash";
        cout << "Enter the amount paid by cash: ";
        cin >> amountPaid;
        cout << "You have successfully paid $" << amountPaid << " by cash. Please pay it at the counter on that day. Thank You!" << endl;
        break;

    case DEBIT_CREDIT_CARD:
        paymentMode = "Credit / Debit Card";
        cout << "Enter the amount paid by credit/debit card: ";
        cin >> amountPaid;

        system("cls");

        cout << "Enter your Credit or Debit Card information:\n";

        while (true) {

            // Variables to store credit card information
            long long cardNumber;
            string cardHolderName;
            int expirationMonth, expirationYear;
            int cvv;

            cout << "Card Number (16 digits): ";
            cin >> cardNumber;

            if (cardNumber >= 1000000000000000LL && cardNumber <= 9999999999999999LL) {
                cout << "Card Holder Name: ";
                cin >> cardHolderName;

                if (!isValidCardHolderName(cardHolderName)) {
                    cout << "\nInvalid card holder name. It must be a non-empty string with only letters.\n";
                }
                else {
                    cout << "Expiration Month (MM): ";
                    cin >> expirationMonth;

                    cout << "Expiration Year (YYYY): ";
                    cin >> expirationYear;

                    if (!isValidExpirationDate(expirationMonth, expirationYear)) {
                        cout << "CVV (3 digits): ";
                        cin >> cvv;
                        if (!isValidCVV(cvv)) {
                            cout << "\nInvalid CVV. It must be a 3-digit number.\n";
                        }
                        else {
                            cout << "You have successfully pay by credit/debit card, Thank You !" << endl;
                            break;
                        }
                    }
                    else {
                        cout << "\nInvalid expiration date.\n";
                    }
                }
            }
            else {
                cout << "\nInvalid credit or debit card number. It must be a 16-digit number.\n";
            }
        }

        // Your logic for card details entry goes here...
        cout << "You have successfully paid $" << amountPaid << " by credit/debit card. Thank You!" << endl;
        break;

    case TOUCH_AND_GO:
        paymentMode = "Touch N Go";
        cout << "Enter the amount paid by touch and go: ";
        cin >> amountPaid;
        cout << "You have successfully paid $" << amountPaid << " by touch and go. Thank You!" << endl;
        break;
    default:
        cout << "Invalid choice. Please enter a number between 1 and 3." << endl;
        break;
    }


    return amountPaid;
}


bool generateOrderDetails(const vector<CategoryBooking>& bookings) {
    char isMemberResponse;
    cout << "\nAre you a member? (Y/N): ";
    cin >> isMemberResponse;
    bool isMember = (isMemberResponse == 'Y' || isMemberResponse == 'y');


    cout << "Here's the details of the order:" << endl << endl;

    cout << setw(18) << "Category" << setw(13) << "Price" << setw(15) << "Quantity" << setw(15) << "Amount" << endl;
    cout << "\t---------------------------------------------------------\n";
    double subtotal = 0.0;

    for (const auto& booking : bookings) {
        cout << setw(15) << booking.category << setw(15) << booking.price << setw(13) << booking.quantity << setw(18);

        double categoryAmount = booking.amount;
        subtotal += categoryAmount;

        cout << categoryAmount << "\n";
    }

    double discountAmount = calculateDiscount(subtotal, isMember);

    cout << "\t---------------------------------------------------------\n\n";

    cout << setw(43) << "Subtotal : " << setw(18) << subtotal << "\n";
    cout << setw(43) << "Discount : " << setw(18) << discountAmount << "\n";
    cout << setw(43) << "Total : " << setw(18) << subtotal - discountAmount << "\n\n";

    cout << "\t---------------------------------------------------------\n";

    return isMember; // Return the isMember value
}


double generateReceipt(const vector<CategoryBooking>& bookings, const string& staffName, const string& paymentMode, double totalAmountPaid, bool isMember) {

    cout << "\n\nHere's your receipt\n";
    cout << "\t\t\t\tCOOL PLAY" << endl << endl;

    // Time
    time_t currentTime = time(nullptr);
    tm localTime;
    if (localtime_s(&localTime, &currentTime) != 0) {
        cerr << "\tError getting the local time!" << endl;
        // Handle error here
    }

    // Displaying the date and time
    cout << "\t\tDate : " << (localTime.tm_year + 1900) << '-'
        << setw(2) << setfill('0') << (localTime.tm_mon + 1) << '-'
        << setw(2) << setfill('0') << localTime.tm_mday << " "
        << setw(2) << setfill('0') << localTime.tm_hour << ':'
        << setw(2) << setfill('0') << localTime.tm_min << ':'
        << setw(2) << setfill('0') << localTime.tm_sec << endl;

    cout << "\t\tStaff: " << staffName << endl;

    // Random order number - Consider using a better method for generating a unique order number
    srand(time(NULL));
    cout << "\t\tOrder number : #" << setw(3) << setfill('0') << rand() % 101 << endl << endl;


    cout << setfill(' ');
    cout << setw(18) << "Category" << setw(13) << "Price" << setw(15) << "Quantity" << setw(15) << "Amount" << endl;
    cout << "\t---------------------------------------------------------\n";
    double subtotal = 0.0;

    for (const auto& booking : bookings) {
        cout << setw(15) << booking.category << setw(15) << booking.price << setw(13) << booking.quantity << setw(18);

        double categoryAmount = booking.amount;
        subtotal += categoryAmount;

        cout << categoryAmount << "\n";
    }


    double discountAmount = calculateDiscount(subtotal, isMember);
    double total = subtotal - discountAmount;

    cout << "\t---------------------------------------------------------\n\n";

    cout << setw(43) << "Subtotal : " << setw(18) << subtotal << "\n";
    cout << setw(43) << "Discount : " << setw(18) << discountAmount << "\n";
    cout << setw(43) << "Total : " << setw(18) << total << "\n";
    // Display total amount paid by user
    cout << setw(43) << "Total amount paid: " << setw(18) << totalAmountPaid << endl;

    // Calculate and display change
    double change = totalAmountPaid - total;
    cout << setw(43) << "Change : " << setw(18) << change << endl << endl;
    cout << "\t---------------------------------------------------------\n";

    cout << "\tPlease retain this receipt for future reference. Thank you." << endl;
    cout << "\tFor any queries, please call our Careline Centre." << endl;
    cout << "\tPhone: +603 2714 8889" << endl;
    cout << "\tFax: +603 2714 8888" << endl;
    cout << "\tVisit us at www.coolplayconcert.com" << endl;
    cout << "\tConnect with us on Facebook: www.facebook.com/coolplayconcert " << endl;
    cout << "\tFollow us on Twitter: www.twitter.com/coolplayconcert" << endl;
    cout << "\t---------------------------------------------------------" << endl << endl;

    return discountAmount;
}


void generateTicket(const vector<CategoryBooking>& bookings) {
    cout << "Here's your ticket" << endl;

    std::cout << R"(
    ==============================================================================
        ____                 ._    .___._
        \_    _ \  __   __ |   |   \__     \  |  __  _.__.
        /     \  \/ /  _  \ /  _  \|   |    |     _/   |  \  \<   |   |
        \      \_ (  <>  |  <>  )   |_ |    |     |   |/  _ \\__    |
         \___ / \_/ \_/|__/ |_|     |__(_  / ___|
                \/                                               \/\/

                         _                                        _ 
                        |--|                                      |--|
             .._       o' o'                     (())))     _    o' o'
            //\\\    |  _                      )) _ _))  ,' ; |  _  
           ((-.-\)  o' |--|  ,;::::;.          (C    )   / /^ o' |--| 
          _))'='(\-.  o' o' ,:;;;;;::.         )\   -'( / /     o' o'
         (          \       :' o o `::       ,-)()  /_.')/                 .
         | | .)(. |\ \      (  (_    )      /  (  `'  /\)    .:izf:,  .  |
         | | _   _| \ \     :| ,==. |:     /  ,   _  / 1  \ .:q568Glip-, \ |
         \ \/ '-' (_\\__::\`--'/::    /  /   / \/ /|\  \-38'^"^`8k='  \L,
          \\\[][]_(\|::,`--',::   /  /   /__/ <(  \  \8) o o 18-' ( /
           :\o*.-.(     '-,':   _    :`.|  L----' )/ ))-.._)(  J  498:- /]      
           :   [   \     |     |=|   '  |\___|,/.' //.   -38, 7~ P88;-'/ /      
           :  | \   \    |  |  ||   |  |    ||  :: (( :   :  ,""'-.,' /       
           :  |  \   \   ;  |   |    |  |    \ \::_)) |  :  ,     ,    /        
           :( |   /  )) /  /|   |    |  |    |    [    |   \\      _;--==--.    
        MJP:  |  /  /  /  / |   |    |  |    |    Y    |CJR (\__:        _:   
           :  | /  / /  /  \   |lf  |  |  CJ|mk  |    | ,--==--.  |`--==--'_|   
                                                                 "   `--==--'

    ================================================================================
                              COOL PLAY LIVE PERFORMANCE
                              SUNDAY 17 DECEMBER 2023 8PM
                            STADIUM BUKIT JALIL KUALA LUMPUR
    ---------------------------------------------------------------------------------
)" << std::endl;

    cout << setfill(' ');
    cout << "      -----------------------------------------------------------------------------" << endl;
    cout << "     |" << setw(15) << "CATEGORY" << setw(10) << "|" << setw(13) << "ROW" << setw(10) << "|" << setw(20) << "SEATS NUMBER" << setw(10) << "|" << endl;

    for (const auto& booking : bookings) {
        // Display the booked seats for this iteration
        for (const auto& reservation : reservationsByCategory[booking.category - 1]) {
            if (reservation.row > 0 && reservation.col > 0) {
                cout << "     |" << setw(11) << booking.category << setw(14) << "|" << setw(12) << reservation.row << setw(11) << "|" << setw(14) << reservation.col << setw(16) << "|" << endl;
            }
        }
    }

    cout << "      ----------------------------------------------------------------------------\n\n" << endl;


}

//
vector<CategoryBooking> allBookings;


// Structure to store daily sales report for each category
struct DailySalesReport {
    int category;
    int quantity;
    double totalSales;
};

// Function to generate and display the daily sales report
void generateDailySalesReport(const vector<DailySalesReport>& dailySalesData, double totalDiscount) {
    // Display the header for the report
    cout << "Daily Sales Report" << endl;
    cout << "------------------------------------------------------" << endl;
    cout << "| Category | Quantity | Total Sales | Total Discount |\n";
    cout << "------------------------------------------------------" << endl;

    // Display the data for each category
    for (const auto& report : dailySalesData) {
        cout << "|    " << setw(1) << report.category << "     |    " << setw(2) << report.quantity << "    |   " << setw(8) << report.totalSales << "  |                |" << endl;
    }

    // Display the separator
    cout << "------------------------------------------------------" << endl;

    // Calculate and display total sales and total discount
    double totalSales = 0.0;
    int totalQuantity = 0;

    for (const auto& report : dailySalesData) {
        totalSales += report.totalSales;
        totalQuantity += report.quantity;
    }

    cout << "| Total    |    " << setw(2) << totalQuantity << "    |   " << setw(8) << totalSales << "  |    " << setw(12) << totalDiscount << "|" << endl;
    cout << "------------------------------------------------------" << endl;
    cout << "Total profit: " << totalSales - totalDiscount << endl;

    // Display the bar chart
    cout << "\nDaily Sales Bar Chart\n";

    for (const auto& report : dailySalesData) {
        cout << "Category " << report.category << " : ";
        for (int i = 0; i < report.quantity; i++) {
            cout << "*";
        }
        cout << endl;
    }
}


void processBookingForSalesReport(const vector<CategoryBooking>& bookings, vector<DailySalesReport>& dailySalesData, double& totalDiscount, bool isMember) {

    // Accumulates the subtotal amount before discounts
    double subtotal = 0.0;

    // Iterate through each booking:
    for (const auto& booking : bookings) {
        bool found = false; // Flag to indicate if a matching category is found in the sales report

        // Accumulate subtotal
        subtotal += booking.amount;

        // Check for an existing category in the sales report
        for (auto& report : dailySalesData) {
            if (report.category == booking.category) {
                // Category found: update quantity and total sales
                report.quantity += booking.quantity;
                report.totalSales += booking.amount;
                found = true;
                break;
            }
        }

        // If the category is not found, create a new report entry
        if (!found) {
            DailySalesReport newReport;
            newReport.category = booking.category;
            newReport.quantity = booking.quantity;
            newReport.totalSales = booking.amount;
            dailySalesData.push_back(newReport);
        }
    }
}

int main() {
    char orderAgain;
    vector<CategoryBooking> bookings;  // Declare the vector outside the loop
    bool isMember;
    double totalDiscount = 0.0;
    vector<DailySalesReport> dailySalesData;
    string currentUser;
    bool loggedIn = false;

    cout << "Welcome to the seat booking system!" << endl;

    while (!loggedIn) {
        int choice;
        cout << "\n1. Login staff id\n2. Register a staff id \nEnter your choice: ";
        cin >> choice;
        cout << endl;

        switch (choice) {
        case 1:
            login(currentUser);
            if (!currentUser.empty()) {
                loggedIn = true;
            }
            break;
        case 2:
            registerUser();
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
            break;
        }
    }

    do {

        bookings.clear();
        for (auto& categoryReservations : reservationsByCategory) {
            categoryReservations.clear();
        }
        allBookings.insert(allBookings.end(), bookings.begin(), bookings.end());
        bool bookMoreCategories = true;

        while (bookMoreCategories) {
            int rowValue, colValue;
            int category = selectCategory();
            displaySeats(category);

            // Book seats for the selected category
            int seatCount = bookSeat(category, &rowValue, &colValue);

            // Calculate the amount for the category
            double unitPrice = getCategoryPrice(category);
            double amount = unitPrice * seatCount;

            // Store booking details for the category
            CategoryBooking booking;
            booking.category = category;
            booking.quantity = seatCount;
            booking.price = unitPrice;
            booking.amount = amount;
            bookings.push_back(booking);

            bookMoreCategories = bookAnotherCategory();

            // Clear the input buffer
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }

        string staffName = currentUser; // Replace with actual staff name obtained during login
        string paymentMode; // Replace with actual payment mode chosen by the user
        double totalAmountPaid; // Replace with the actual total amount paid entered by the user

        bool validPayment = false;
        int paymentMethod;

        isMember = generateOrderDetails(bookings); // Get isMember directly

        while (!validPayment) {
            cout << "\nChoose Payment Method:\n";
            cout << "1. Cash\n";
            cout << "2. Credit/Debit Card\n";
            cout << "3. Touch and Go\n";
            cout << "Enter your choice (1-3): ";
            cin >> paymentMethod;

            switch (paymentMethod) {
            case 1:
                totalAmountPaid = paymentProcess(1);
                validPayment = true;
                break;
            case 2:
                totalAmountPaid = paymentProcess(2);
                // string paymentMode = "Credit/Debit Card"; /
                validPayment = true;
                break;
            case 3:
                totalAmountPaid = paymentProcess(3);
                // string paymentMode = "Touch N Go"; /
                validPayment = true;
                break;
            default:
                cout << "Invalid choice. Please enter a number between 1 and 3." << endl;
                break;
            }
        }



        processBookingForSalesReport(bookings, dailySalesData, totalDiscount, isMember);
        double discountForOrder = generateReceipt(bookings, staffName, paymentMode, totalAmountPaid, isMember);
        totalDiscount += discountForOrder;  // <-- Accumulation of discount



        generateTicket(bookings);

        cout << "\nDo u want to order again. (Y/N): ";
        cin >> orderAgain;
        cout << endl;


    } while (orderAgain == 'Y' || orderAgain == 'y');

    generateDailySalesReport(dailySalesData, totalDiscount);


    return 0;
}
