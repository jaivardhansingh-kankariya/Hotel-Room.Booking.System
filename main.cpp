#include<iostream>
#include<string>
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
            int total = baseRate * nights;
            cout<<total;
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
    bool checkAvailaiblity() const{
            return isAvailable;
    }

    //Get Room number
    int getRoomNo()  const{
        return roomNo;
    }

    //virtural Destructor
    virtual ~Room(){}
};

int main(){
    Guest g(101,"Rahul sharma","9876543210");
    Room r(101, 1000);
    r.bookRoom(g);
    r.releaseRoom();
    r.displayRoom();
    r.calculateTariff(3);
}
