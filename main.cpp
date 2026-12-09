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

           cout<<"Enter Phone Number: \n";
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

        // parameter takes address of pointer to a room object.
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
   

int main()
{
    // Creating room objects
    Room r(101, 1000);
    ACRoom ac(102, 1000, 200);
    suiteRoom sr(103, 1000, 200, 500);

    // Creating hotel object
    Hotel h1;

    // Adding rooms to hotel
    h1.addRoom(&r);
    h1.addRoom(&ac);
    h1.addRoom(&sr);

    int choice;
    int roomNumber;
    int nights;

    // Menu-driven system
    while (true)
    {
        cout << "\n========== HOTEL ROOM BOOKING SYSTEM ==========\n";
        cout << "1. Display All Rooms\n";
        cout << "2. Book a Room\n";
        cout << "3. Checkout\n";
        cout << "4. Find a Room\n";
        cout << "5. Release a Room\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                h1.displayAllRooms();
                break;

            case 2:
            {
                Guest g;

                cout << "\nEnter Guest Details:\n";
                g.inputGuestDetails();

                cout << "Enter Room Number: \n";
                cin >> roomNumber;

                h1.bookRoom(roomNumber, g);
                break;
            }

            case 3:
                cout << "Enter Room Number: \n";
                cin >> roomNumber;

                cout << "Enter Number of Nights: \n";
                cin >> nights;

                try
                {
                    h1.checkout(roomNumber, nights);
                }
                catch (invalid_argument &e)
                {
                    cout << "Error: " << e.what() << endl;
                }
                break;

            case 4:
            {
                cout << "Enter Room Number: \n";
                cin >> roomNumber;

                Room* found = h1.findRoom(roomNumber);

                if (found != nullptr)
                {
                    cout << "\nRoom Found!\n";
                    found->displayRoom();
                }
                else
                {
                    cout << "\nRoom Not Found!\n";
                }
                break;
            }

            case 5:
                cout << "Enter Room Number: \n";
                cin >> roomNumber;

                h1.releaseRoom(roomNumber);
                break;

            case 0:
                cout << "\nThank you for using our system!\n";
                return 0;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }
    }

    return 0;
}