#include<iostream>
#include<string>
#include <fstream>
#include <iomanip>
#include <stdexcept>
using namespace std;

class Guest{
    private:
    int guestId;
    string guestName;
    string phone;

    public:
    //Default constructor
        Guest(){
                guestId = 0;
                guestName = "";
                phone = "";
        }
    
    // Parametrized constructor
        Guest(int id, string name, string guestPhone){
            guestId = id;
            guestName = name;
            phone = guestPhone;
        }

       void inputGuestDetails(){
           cout<<"Enter the guest Id: \n";
           cin>>guestId;

           cout<<"Enter guest Name: \n";
           cin>>guestName;

           cout<<"Enter Phone Number: ";
           cin>>phone;
        }

        void displayDetails(){
            cout<<"Guest ID: "<<guestId<<endl;
            cout<<"Guest Name: "<<guestName<<endl;
            cout<<"Phone: "<<phone<<endl;
        }

        //Getter methods,to use the data in another class as well
        int getGuestId(){
            return guestId;
        }

        string getGuestName(){
            return guestName;
        }
};

class Room{
    protected:
        int roomNo;
        double baseRate;
        bool isAvailable;
        Guest currentGuest;
        bool hasGuest;
    
    public:
    //Default constructor
        Room(){
            roomNo = 0;
            baseRate = 0.0;
            isAvailable = true;
            hasGuest = false;
        }

    // Parmetrised constructor
        Room(int rNo, double rate){
            roomNo = rNo;
            baseRate = rate;
            isAvailable = true;
            hasGuest = false; 
        }

     //vitrual method for polymorphic tariff calculatios
        virtual double calculateTariff(int nights){
            double total = baseRate * nights;
            return total;
        }

    virtual void displayRoom(){
        cout<<"Room No: "<<roomNo<<endl;
        cout<<"Base Rate: "<<baseRate<<endl;
        cout<<"Available: "<<(isAvailable ? "yes" : "No")<<endl;
        if (hasGuest){
            cout<<"Current Guest: "<<endl;
            currentGuest.displayDetails();
        }
    }

    //Book Room for guest
    bool bookRoom(Guest g){
        if(!isAvailable){
            cout<<"Room "<<roomNo<<" is already booked."<<endl;
            return false;
        }
        currentGuest = g;
        hasGuest = true;
        isAvailable = false;
        return true;
    }

    //Release Room when Guest check-out
    void releaseRoom(){
        currentGuest = Guest();
        hasGuest = false;
        isAvailable = true;
    }

    //check availaibility
    bool checkAvailability() const{
         return isAvailable;
    }

    //Get Room number
    int getRoomNo()  const{
        return roomNo;
    }

    //virtural Destructor
    virtual ~Room(){}
};

//inherited class 
class ACRoom : public Room {
    protected:
        int acServiceCharge;
    public:
        ACRoom(){
            acServiceCharge = 0;
        }

        ACRoom(int rNo, double Rate, int acCharge) {
        roomNo = rNo;
        baseRate = Rate;
        acServiceCharge = acCharge;
        isAvailable = true;
        hasGuest = false;
        }

        // tariff charges for ac rooms
        double calculateTariff(int nights) override {
            return (baseRate + acServiceCharge) * nights;
        }
};

// inherited class from ac room class.
class suiteRoom : public ACRoom {
        private:
            int suiteRoomCharge;

        public:

            suiteRoom(){
                suiteRoomCharge = 0;
            }

            suiteRoom(int rNo, double Rate, int acCharge, int suiteCharge) {
                roomNo = rNo;
                baseRate = Rate;
                acServiceCharge = acCharge;
                suiteRoomCharge = suiteCharge;
                isAvailable = true;
                hasGuest = false;
            }
        // tariff charges for suite rooms, ac rooms included.
        double calculateTariff(int nights) override {
            return (baseRate + acServiceCharge + suiteRoomCharge) * nights;
}

};

class Hotel{
        private:
        //array of pointers. (each pointer contains the memory of room object.)
            Room* room[50];
            int totalRooms; // currently registered rooms.
        public:
            Hotel(){
                totalRooms = 0;
            }

            void displayAllRooms(){
                if (totalRooms == 0) {
                    cout << "No rooms registered." << endl;
                    return;
                }
                for (int i = 0; i < totalRooms; i++) {
                    room[i]->displayRoom();
                }
            }

        // parameter takes a pointer to a room object.
            void addRoom(Room* r){
                if (totalRooms == 50)
                {
                    cout<<"No Rooms are available";
                    return;
                }
                room[totalRooms] = r; //add Room address to the array.
                totalRooms++;  // increase the total Room count.
            }

        //findRoom returns pointer of the actual Room stored in room array.
            Room* findRoom(int roomNumber){

                for (int i = 0; i < totalRooms; i++)
                {
                   if (room[i]->getRoomNo() == roomNumber )
                   {
                        return room[i];
                   }
                }

                return nullptr;
            }

           void bookRoom(int roomNumber, Guest g) {

            Room* foundRoom = findRoom(roomNumber); /*takes the memor address returned by "findRoom" 
                                                      and saves it in a new pointer variable "foundRoom". */
                if (foundRoom == nullptr) {
                    cout << "\nRoom not found\n";
                }
                else {
                    if (foundRoom->bookRoom(g)) {
                        cout << "\nRoom booked successfully!\n";
                    }
                }

            }

            
            void releaseRoom(int roomNumber) {

                Room* foundRoom = findRoom(roomNumber);

                if (foundRoom == nullptr) {
                    cout << "\nRoom not found.\n";
                    return;
                }

                if (foundRoom->checkAvailability()) {
                    cout << "\nRoom is already available. Cannot release it again.\n";
                    return;
                }

                foundRoom->releaseRoom();

                cout << "\nRoom released successfully!\n";
            }



           
            void checkout(int roomNumber, int nights) {

                if (nights <= 0) {
                    throw invalid_argument("Number of nights must be greater than zero."); //throw exception if entered a wrong value.
                }

                Room* foundRoom = findRoom(roomNumber);

                if (foundRoom == nullptr) {
                    cout << "Room not found\n";
                    return;
                }

                if (foundRoom->checkAvailability()) {
                    cout << "Room is not booked\n";
                    return;
                }

                double roomCharges = foundRoom->calculateTariff(nights);
                double tax = roomCharges * 0.05;
                double total = roomCharges + tax;

                cout << "\n========== HOTEL INVOICE ==========\n";
                cout << "Room Number: " << roomNumber << endl;
                cout << "Number of Nights: " << nights << endl;

                cout << fixed << setprecision(2); // display clean results .

                cout << "Room Charges: Rs. " << roomCharges << endl;
                cout << "GST (5%): Rs. " << tax << endl;
                cout << "Final Amount: Rs. " << total << endl;
                cout << "===================================\n";

                // Save booking record
                ofstream file("bookings.txt", ios::app);

                if (file.is_open()) {
                    file << "Room: " << roomNumber
                        << ", Nights: " << nights
                        << ", Charges: " << roomCharges
                        << ", GST: " << tax
                        << ", Total: " << total << endl;

                    file.close();
                    cout << "Booking record saved.\n";
                }
                else {
                    cout << "Unable to save booking record.\n";
                }

                foundRoom->releaseRoom();

                cout << "Checkout successful. Room released.\n";
            }

};
   

int main() {

    cout << "========== HOTEL ROOM BOOKING SYSTEM ==========\n";

    // TEST 1: Create objects
    cout << "\nTEST 1: ROOM CREATION\n";

    Room r(101, 1000);
    ACRoom ac(102, 1000, 200);
    suiteRoom sr(103, 1000, 200, 500);

    Hotel h1;

    h1.addRoom(&r);
    h1.addRoom(&ac);
    h1.addRoom(&sr);

    cout << "Three rooms registered successfully.\n";


    // TEST 2: Display all rooms
    cout << "\nTEST 2: DISPLAY ALL ROOMS\n";

    h1.displayAllRooms();


    // TEST 3: Find room
    cout << "\nTEST 3: FIND ROOM\n";

    Room* found = h1.findRoom(102);

    if (found != nullptr) {
        cout << "Room found successfully.\n";
        found->displayRoom();
    }
    else {
        cout << "Room not found.\n";
    }


    // TEST 4: Tariff calculation
    cout << "\nTEST 4: TARIFF CALCULATION\n";

    cout << "Normal Room (3 nights): Rs. "
         << r.calculateTariff(3) << endl;

    cout << "AC Room (3 nights): Rs. "
         << ac.calculateTariff(3) << endl;

    cout << "Suite Room (3 nights): Rs. "
         << sr.calculateTariff(3) << endl;


    // TEST 5: Runtime polymorphism
    cout << "\nTEST 5: RUNTIME POLYMORPHISM\n";

    Room* roomList[3] = {&r, &ac, &sr};

    for (int i = 0; i < 3; i++) {
        cout << "Room " << roomList[i]->getRoomNo()
             << " (2 nights): Rs. "
             << roomList[i]->calculateTariff(2) << endl;
    }


    // TEST 6: Guest creation
    cout << "\nTEST 6: GUEST DETAILS\n";

    Guest g1(201, "Rahul", "9876543210");

    g1.displayDetails();


    // TEST 7: Book room
    cout << "\nTEST 7: ROOM BOOKING\n";

    h1.bookRoom(102, g1);

    h1.displayAllRooms();


    // TEST 8: Duplicate booking
    cout << "\nTEST 8: DUPLICATE BOOKING\n";

    h1.bookRoom(102, g1);


    // TEST 9: Invalid room booking
    cout << "\nTEST 9: INVALID ROOM BOOKING\n";

    h1.bookRoom(999, g1);


    // TEST 10: Checkout and invoice
    cout << "\nTEST 10: CHECKOUT AND BILLING\n";

    try {
        h1.checkout(102, 3);
    }
    catch (const invalid_argument& e) {
        cout << "Exception caught: " << e.what() << endl;
    }


    // TEST 11: Repeated checkout
    cout << "\nTEST 11: REPEATED CHECKOUT\n";

    h1.checkout(102, 3);


    // TEST 12: Exception handling
    cout << "\nTEST 12: INVALID NIGHT INPUT\n";

    try {
        h1.checkout(103, 0);
    }
    catch (const invalid_argument& e) {
        cout << "Exception caught: " << e.what() << endl;
    }


    // TEST 13: Release room
    cout << "\nTEST 13: ROOM RELEASE\n";

    h1.bookRoom(101, g1);
    h1.releaseRoom(101);


    // TEST 14: Final room status
    cout << "\nTEST 14: FINAL ROOM STATUS\n";

    h1.displayAllRooms();


    cout << "\n========== ALL TESTS COMPLETED ==========\n";

    return 0;
}

