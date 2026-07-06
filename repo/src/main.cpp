#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// CONSTANTS
const int MAX = 500;
string systemUsername = "admin";
string systemPassword = "1234";

// MEMBER ARRAYS
int memberId[MAX];
string memberName[MAX];
string memberPhone[MAX];
int memberCount = 0;

// BOOKING ARRAYS
int bookingId[MAX];
int bookingMemberId[MAX];
string bookingMemberName[MAX];
string bookingSport[MAX];
int bookingCount = 0;
string bookingDate[MAX];
string bookingTime[MAX];
int bookingDuration[MAX];

// EQUIPMENT ARRAYS
int equipMemberId[MAX];
string equipMemberName[MAX];
string equipSport[MAX];
string equipItem[MAX];
bool equipReturned[MAX];
int equipCount = 0;
const int DAMAGE_FINE = 500;
bool equipDamaged[MAX];
int equipFine[MAX];

// FILE NAMES
string MEMBER_FILE = "members.csv";
string BOOKING_FILE = "bookings.csv";
string EQUIP_FILE = "equipment.csv";

void showEquipment();
// MEMBER FUNCTIONS
void saveMembers()
{
    ofstream file(MEMBER_FILE);
    file << "ID NAME PHONE\n";

    for (int i = 0; i < memberCount; i++)
    {
        file << memberId[i] << " "
             << "\"" << memberName[i] << "\"" << " " // preserve full name
             << memberPhone[i] << "\n";
    }
    file.close();
}

void registerMember()
{
    cout << "\n===== REGISTER MEMBER =====\n";
    if (memberCount >= MAX)
    {
        cout << "Member list full. Cannot add more.\n";
        return;
    }

    memberId[memberCount] = memberCount + 1;

    cout << "Enter Name  : ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear leftover newline from previous input
    getline(cin, memberName[memberCount]);               // read full name with spaces

    cout << "Enter Phone : ";
    cin >> memberPhone[memberCount];

    cout << "Member ID Assigned: " << memberId[memberCount] << endl;

    memberCount++;
    saveMembers();
}

void showMembers()
{
    cout << "\n===== ALL MEMBERS =====\n";
    cout << left
         << setw(5) << "ID"
         << setw(20) << "NAME"
         << setw(15) << "PHONE" << endl;
    cout << "------------------------------------------\n";

    for (int i = 0; i < memberCount; i++)
    {
        cout << left
             << setw(5) << memberId[i]
             << setw(20) << memberName[i]
             << setw(15) << memberPhone[i] << endl;
    }
}

// BOOKING FUNCTIONS
void saveBookings()
{
    ofstream file(BOOKING_FILE);
    file << "ID MEMBER SPORT DATE TIME DURATION\n";
    string line;

    for (int i = 0; i < bookingCount; i++)
    {
        file << bookingId[i] << " "
             << bookingMemberId[i] << " "
             << "\"" << bookingMemberName[i] << "\"" << " "
             << bookingSport[i] << " "
             << bookingDate[i] << " "
             << bookingTime[i] << " "
             << bookingDuration[i] << "\n";
    }

    file.close();
}
// CLASH CHECK
bool clash(string sport, string date, string time)
{
    for (int i = 0; i < bookingCount; i++)
    {
        if (bookingSport[i] == sport &&
            bookingDate[i] == date &&
            bookingTime[i] == time)
        {

            return true; // already booked
        }
    }
    return false;
}

void createBooking()
{
    showMembers();
    cout << "\n===== CREATE BOOKING =====\n";

    int id;
    cout << "Enter Member ID: ";
    cin >> id;

    if (id < 1 || id > memberCount)
    {
        cout << "Invalid Member ID.\n";
        return;
    }

    if (bookingCount >= MAX)
    {
        cout << "Booking list full. Cannot create more.\n";
        return;
    }

    int sportChoice;
    cout << "Choose Sport:\n";
    cout << "1. Basketball\n";
    cout << "2. Badminton\n";
    cout << "3. Football\n";
    cout << "Enter choice (1-3): ";
    cin >> sportChoice;

    if (sportChoice == 1)
        bookingSport[bookingCount] = "Basketball";
    else if (sportChoice == 2)
        bookingSport[bookingCount] = "Badminton";
    else if (sportChoice == 3)
        bookingSport[bookingCount] = "Football";
    else
    {
        cout << "Invalid sport choice.\n";
        return;
    }

    cout << "Enter Date (DD-MM-YYYY): ";
    cin >> bookingDate[bookingCount];

    cout << "Enter Start Time (HH:MM): ";
    cin >> bookingTime[bookingCount];

    cout << "Enter Duration (minutes): ";
    cin >> bookingDuration[bookingCount];

    if (clash(bookingSport[bookingCount],
              bookingDate[bookingCount],
              bookingTime[bookingCount]))
    {

        cout << "This slot is already booked.\n";
        return;
    }

    bookingId[bookingCount] = bookingCount + 1;
    bookingMemberId[bookingCount] = id;
    bookingMemberName[bookingCount] = memberName[id - 1];

    cout << "Booking Created Successfully!\n";
    cout << "Booking ID: " << bookingId[bookingCount] << endl;

    bookingCount++;
    saveBookings();
}

void showBookings()
{
    cout << "\n===== ALL BOOKINGS =====\n";
    cout << left
         << setw(5) << "ID"
         << setw(15) << "MEMBER"
         << setw(15) << "SPORT"
         << setw(15) << "DATE"
         << setw(10) << "TIME"
         << setw(10) << "DURATION" << endl;

    cout << "-------------------------------------------------------------\n";

    for (int i = 0; i < bookingCount; i++)
    {
        cout << left
             << setw(5) << bookingId[i]
             << setw(15) << bookingMemberName[i]
             << setw(15) << bookingSport[i]
             << setw(15) << bookingDate[i]
             << setw(10) << bookingTime[i]
             << setw(5) << bookingDuration[i] << "minutes" << endl;
    }
}

void cancelBooking()
{
    cout << "\n===== CANCEL BOOKING =====\n";
    showBookings();

    int id;
    cout << "Enter Booking ID: ";
    cin >> id;

    for (int i = 0; i < bookingCount; i++)
    {
        if (bookingId[i] == id)
        {
            for (int j = i; j < bookingCount - 1; j++)
            {
                bookingId[j] = bookingId[j + 1];
                bookingMemberId[j] = bookingMemberId[j + 1];
                bookingMemberName[j] = bookingMemberName[j + 1];
                bookingSport[j] = bookingSport[j + 1];
                bookingDate[j] = bookingDate[j + 1];
                bookingTime[j] = bookingTime[j + 1];
                bookingDuration[j] = bookingDuration[j + 1];
            }
            bookingCount--;
            saveBookings();
            cout << "Booking Cancelled.\n";
            return;
        }
    }
    cout << "Booking ID not found.\n";
}

// EQUIPMENT FUNCTIONS
void saveEquipment()
{
    ofstream file(EQUIP_FILE);
    file << "MemberID MemberName Sport Item Returned Damaged Fine\n";
    for (int i = 0; i < equipCount; i++)
    {
        file << equipMemberId[i] << " "
             << "\"" << equipMemberName[i] << "\"" << " "
             << equipSport[i] << " "
             << equipItem[i] << " "
             << (equipReturned[i] ? 1 : 0) << " "
             << (equipDamaged[i] ? 1 : 0) << " "
             << equipFine[i] << "\n";
    }
    file.close();
}

void issueEquipment()
{
    cout << "\n===== ISSUE EQUIPMENT =====\n";
    showMembers();

    if (equipCount >= MAX)
    {
        cout << "Equipment record list full. Cannot add more.\n";
        return;
    }

    cout << "Enter Member ID: ";
    cin >> equipMemberId[equipCount];

    if (equipMemberId[equipCount] < 1 || equipMemberId[equipCount] > memberCount)
    {
        cout << "Invalid Member ID.\n";
        return;
    }

    equipMemberName[equipCount] = memberName[equipMemberId[equipCount] - 1];
    int sportChoice;
    cout << "Choose Sport:\n";
    cout << "1. Basketball\n";
    cout << "2. Badminton\n";
    cout << "3. Football\n";
    cout << "Enter choice (1-3): ";
    cin >> sportChoice;

    if (sportChoice == 1)
    {
        equipSport[equipCount] = "Basketball";
        equipItem[equipCount] = "Basketball";
    }
    else if (sportChoice == 2)
    {
        equipSport[equipCount] = "Badminton";
        equipItem[equipCount] = "BadmintonKit";
    }
    else if (sportChoice == 3)
    {
        equipSport[equipCount] = "Football";
        equipItem[equipCount] = "Football";
    }
    else
    {
        cout << "Invalid sport choice.\n";

        return;
    }

    equipReturned[equipCount] = false;
    equipDamaged[equipCount] = false;
    equipFine[equipCount] = 0;

    equipCount++;
    saveEquipment();
    cout << "Equipment Issued.\n";
}

void returnEquipment()
{
    showMembers();
    showEquipment();
    cout << "\n===== RETURN EQUIPMENT =====\n";
    int id;
    cout << "Enter Member ID: ";
    cin >> id;

    if (id < 1 || id > memberCount)
    {
        cout << "Invalid Member ID.\n";
        return;
    }

    for (int i = 0; i < equipCount; i++)
    {
        if (equipMemberId[i] == id && !equipReturned[i])
        {
            equipReturned[i] = true;

            char damaged;
            cout << "Is the item damaged? (y/n): ";
            cin >> damaged;

            if (damaged == 'y' || damaged == 'Y')
            {
                equipDamaged[i] = true;
                equipFine[i] = DAMAGE_FINE;
                cout << "Item marked as damaged. Fine imposed: "
                     << DAMAGE_FINE << " PKR\n";
            }
            else
            {
                equipDamaged[i] = false;
                equipFine[i] = 0;
                cout << "Item returned in good condition.\n";
            }

            saveEquipment();
            return;
        }
    }
    cout << "No equipment found for this member or already returned.\n";
}

void showEquipment()
{
    cout << "\n===== EQUIPMENT RECORDS =====\n";
    cout << left
         << setw(15) << "MEMBER"
         << setw(20) << "ITEM"
         << setw(10) << "RETURNED"
         << setw(10) << "DAMAGED"
         << setw(10) << "FINE" << endl;
    cout << "-------------------------------------------------------------\n";

    for (int i = 0; i < equipCount; i++)
    {
        cout << left
             << setw(15) << equipMemberName[i]
             << setw(20) << equipItem[i]
             << setw(10) << (equipReturned[i] ? "Yes" : "No")
             << setw(10) << (equipDamaged[i] ? "Yes" : "No")
             << setw(10) << equipFine[i] << endl;
    }
}

void menu()
{
    int choice;
    // MAIN MENU
    do
    {
        cout << "\n===== Air University SPORTS MANAGEMENT SYSTEM =====\n";
        cout << "1. Register Member\n";
        cout << "2. Show Members\n";
        cout << "3. Create Booking\n";
        cout << "4. Show Bookings\n";
        cout << "5. Cancel Booking\n";
        cout << "6. Issue Equipment\n";
        cout << "7. Return Equipment\n";
        cout << "8. Show Equipment Records\n";
        cout << "9. Exit\n";
        cout << "Choose Option: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            registerMember();
            break;
        case 2:
            showMembers();
            break;
        case 3:
            createBooking();
            break;
        case 4:
            showBookings();
            break;
        case 5:
            cancelBooking();
            break;
        case 6:
            issueEquipment();
            break;
        case 7:
            returnEquipment();
            break;
        case 8:
            showEquipment();
            break;
        case 9:
            cout << "Program Ended.\n";
            break;
        default:
            cout << "Invalid Choice!\n";
        }

    } while (choice != 9);
}
bool login()
{
    string user, pass;
    int attempts = 3;

    while (attempts > 0)
    {
        cout << "\n===== LOGIN =====\n";
        cout << "Username: ";
        cin >> user;
        cout << "Password: ";
        cin >> pass;

        if (user == systemUsername && pass == systemPassword)
        {
            cout << "\nLogin Successful!\n";
            return true;
        }
        else
        {
            attempts--;
            cout << "Invalid credentials. Attempts left: " << attempts << endl;
        }
    }

    cout << "\nToo many failed attempts. \n";
    return false;
}
void loadMembers()
{
    ifstream file(MEMBER_FILE);
    if (!file)
        return;

    string temp;
    file >> temp >> temp >> temp; // skip header

    memberCount = 0;
    while (file >> memberId[memberCount])
    {
        file >> ws;                                  // eat whitespace
        getline(file, memberName[memberCount], '"'); // skip until first quote
        getline(file, memberName[memberCount], '"'); // read inside quotes
        file >> memberPhone[memberCount];
        memberCount++;
    }
    file.close();
}

void loadBookings()
{
    ifstream file(BOOKING_FILE);

    if (!file)
        return;

    // Skip header line completely
    string headerLine;
    getline(file, headerLine);

    bookingCount = 0;

    while (bookingCount < MAX)
    {
        if (!(file >> bookingId[bookingCount] >> bookingMemberId[bookingCount]))
            break;

        file >> ws;
        if (file.peek() == '"')
        {
            file.get();
            getline(file, bookingMemberName[bookingCount], '"');
        }
        else
        {
            // Fallback for older rows without quotes
            file >> bookingMemberName[bookingCount];
        }

        if (!(file >> bookingSport[bookingCount] >> bookingDate[bookingCount] >> bookingTime[bookingCount] >> bookingDuration[bookingCount]))
            break;

        bookingCount++;
    }

    file.close();
}
void loadEquipment()
{
    ifstream file(EQUIP_FILE);
    if (!file)
        return;

    // Skip full header line
    string headerLine;
    getline(file, headerLine);

    equipCount = 0;

    while (equipCount < MAX)
    {
        if (!(file >> equipMemberId[equipCount]))
            break;

        file >> ws;
        if (file.peek() == '"')
        {
            file.get();
            getline(file, equipMemberName[equipCount], '"');
        }
        else
        {
            // Fallback for older rows without quotes
            file >> equipMemberName[equipCount];
        }

        int returnedInt = 0, damagedInt = 0;
        if (!(file >> equipSport[equipCount] >> equipItem[equipCount] >> returnedInt >> damagedInt >> equipFine[equipCount]))
            break;

        equipReturned[equipCount] = (returnedInt != 0);
        equipDamaged[equipCount] = (damagedInt != 0);
        equipCount++;
    }
    file.close();
}
void loadAll()
{
    loadMembers();
    loadBookings();
    loadEquipment();
}
int main()
{
    loadAll();
    if (login())
    {
        menu();
    }
    return 0;
}