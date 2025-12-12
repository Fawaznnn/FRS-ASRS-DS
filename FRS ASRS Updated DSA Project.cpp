#include <iostream>
#include <string>
using namespace std;

                                      /* =========================================================
                                                         CLASS: LINKED LIST (FLIGHTS)
                                           ========================================================= */



struct Flight
{
    int id;
    string destination;
    int price;

    Flight* next;
};
class FlightList
{
public:
    Flight* head;

    FlightList()
    {
        head = NULL;
    }

    void addFlight(int id, string dest, int price)
    {
        Flight* n = new Flight;

        n->id = id;
        n->destination = dest;
        n->price = price;
        n->next = NULL;

        if (head == NULL)
        {
            head = n;
        }
        else
        {
            Flight* temp = head;

            while (temp->next != NULL)
            {
                temp = temp->next;
            }

            temp->next = n;
        }
    } 
                                                    

    void showFlights()
    {
        cout << "\t\t\t\t\t\t\t\n================= AVAILABLE FLIGHTS =================\n\n";

        Flight* temp = head;

        while (temp != NULL)
        {
            cout << "Flight ID: " << temp->id << endl;
            cout << "Destination: " << temp->destination << endl;
            cout << "Ticket Price: Rs. " << temp->price << endl;

            cout << "--------------------------------------------------\n";

            temp = temp->next;
        }
    }


    Flight* findFlight(int id)
    {
        Flight* temp = head;

        while (temp != NULL)
        {
            if (temp->id == id)
            {
                return temp;
            }

            temp = temp->next;
        }

        return NULL;
    }
};









                                           /* =========================================================
                                                           C  LASS: QUEUE (BOOKINGS)
                                              ========================================================= */

struct Booking
{
    string name;
    int flightID;

    Booking* next;
};
class BookingQueue
{
public:
    Booking* frontQ;
    Booking* rearQ;

    BookingQueue()
    {
        frontQ = NULL;
        rearQ = NULL;
    }



    void addBooking(string name, int fid)
    {
        Booking* n = new Booking;

        n->name = name;
        n->flightID = fid;
        n->next = NULL;

        if (rearQ == NULL)
        {
            frontQ = rearQ = n;
        }
        else
        {
            rearQ->next = n;
            rearQ = n;
        }

        cout << "\nYour booking has been added to the waiting queue.\n";
    }



    Booking* removeBooking()
    {
        if (frontQ == NULL)
            return NULL;

        Booking* temp = frontQ;

        frontQ = frontQ->next;

        if (frontQ == NULL)
            rearQ = NULL;

        return temp;
    }
};









                                    /* =========================================================
                                              CLASS: STACK (CANCELED BOOKINGS)
                                       ========================================================= */

struct CancelNode
{
    Booking* data;
    CancelNode* next;
};
class CancelStack
{
public:
    CancelNode* topStack;

    CancelStack()
    {
        topStack = NULL;
    }


    /* Push canceled booking */
    void pushCancel(Booking* b)
    {
        CancelNode* n = new CancelNode;

        n->data = b;
        n->next = topStack;

        topStack = n;
    }




    Booking* popCancel()
    {
        if (topStack == NULL)
            return NULL;

        CancelNode* temp = topStack;

        topStack = topStack->next;

        Booking* b = temp->data;

        delete temp;

        return b;
    }
};






                                     /* =========================================================
                                                              MAIN MENU
                                        ========================================================= */

void menu(FlightList &flights, BookingQueue &queue, CancelStack &stack)
{
    int choice;

    while (true)
    {
cout << "\n\n";
cout << "                               =============================================\n";
cout << "                                      FLIGHT RESERVATION SYSTEM (AIR-SIAL)\n";
cout << "                               =============================================\n\n";

cout << "                                          1. Show All Flights\n";
cout << "                                          2. Book a Flight\n";
cout << "                                          3. Print Next Ticket (Queue)\n";
cout << "                                          4. Cancel Next Booking\n";
cout << "                                          5. Undo Cancel (Stack)\n";
cout << "                                          6. Exit Program\n\n";

cout << "                               ---------------------------------------------\n";
cout << "                                          Enter your choice: ";
cin >> choice;




       
        if (choice == 1)
        {
            flights.showFlights();
        }

        
        else if (choice == 2)
        {
            string name;
            int id;

            cout << "\nEnter Your Name: ";
            cin >> name;

            cout << "\nChoose a flight to book:\n";
            flights.showFlights();

            cout << "\nEnter Flight ID: ";
            cin >> id;

            Flight* f = flights.findFlight(id);

            if (f == NULL)
            {
                cout << "\nInvalid Flight ID!\n";
            }
            else
            {
                queue.addBooking(name, id);
                cout << "\nBooking confirmed for " << f->destination << "!\n";
            }
        }

        
        else if (choice == 3)
        {
            Booking* b = queue.removeBooking();

            if (b == NULL)
            {
                cout << "\nNo bookings in the queue!\n";
            }
            else
            {
                Flight* f = flights.findFlight(b->flightID);

                cout << "\n================= TICKET =================\n";
                cout << "Passenger Name: " << b->name << endl;
                cout << "Destination: " << f->destination << endl;
                cout << "Price: Rs. " << f->price << endl;
                cout << "==========================================\n";
            }
        }

        
        else if (choice == 4)
        {
            Booking* b = queue.removeBooking();

            if (b == NULL)
            {
                cout << "\nNo booking available to cancel!\n";
            }
            else
            {
                stack.pushCancel(b);
                cout << "\nBooking canceled and moved to stack.\n";
            }
        }

       
        else if (choice == 5)
        {
            Booking* b = stack.popCancel();

            if (b == NULL)
            {
                cout << "\nNo canceled bookings to restore!\n";
            }
            else
            {
                queue.addBooking(b->name, b->flightID);
                cout << "\nLast canceled booking restored!\n";
            }
        }

        
        else if (choice == 6)
        {
            cout << "\nThank you for using the system!\n";
            break;
        }

        else
        {
            cout << "\nInvalid option! Please try again.\n";
        }
    }
}











                                 /* =========================================================
                                                         MAIN FUNCTION
                                    ========================================================= */

int main()
{
    FlightList flights;
    BookingQueue queue;
    CancelStack stack;

flights.addFlight(1, "Dubai", 140000);
flights.addFlight(2, "Canada", 355000);
flights.addFlight(3, "UK", 321000);
flights.addFlight(4, "USA", 120000);
flights.addFlight(5, "Saudi Arabia", 115000);
flights.addFlight(6, "Japan", 114000);
flights.addFlight(7, "Qatar", 132000);
flights.addFlight(8, "Turkey", 98000);
flights.addFlight(9, "Germany", 210000);
flights.addFlight(10, "France", 205000);
flights.addFlight(11, "Italy", 198000);
flights.addFlight(12, "Australia", 370000);
flights.addFlight(13, "Malaysia", 86000);
flights.addFlight(14, "Singapore", 110000);
flights.addFlight(15, "Thailand", 92000);
flights.addFlight(16, "China", 150000);
flights.addFlight(17, "South Korea", 160000);
flights.addFlight(18, "Spain", 175000);
flights.addFlight(19, "Switzerland", 260000);
flights.addFlight(20, "Netherlands", 195000);
flights.addFlight(21, "Norway", 235000);
flights.addFlight(22, "Sweden", 225000);
flights.addFlight(23, "Denmark", 215000);
flights.addFlight(24, "Finland", 220000);
flights.addFlight(25, "South Africa", 180000);
flights.addFlight(26, "Egypt", 95000);
flights.addFlight(27, "Oman", 78000);
flights.addFlight(28, "Kuwait", 90000);
flights.addFlight(29, "Bahrain", 87000);
flights.addFlight(30, "Iran", 70000);
flights.addFlight(31, "Iraq", 82000);
flights.addFlight(32, "Brazil", 330000);
flights.addFlight(33, "Argentina", 340000);
flights.addFlight(34, "Mexico", 250000);
flights.addFlight(35, "New Zealand", 390000);
flights.addFlight(36, "Portugal", 185000);
flights.addFlight(37, "Austria", 200000);
flights.addFlight(38, "Belgium", 198000);
flights.addFlight(39, "Ireland", 210000);
flights.addFlight(40, "Russia", 160000);
flights.addFlight(41, "Poland", 155000);
flights.addFlight(42, "Czech Republic", 158000);
flights.addFlight(43, "Hungary", 152000);
flights.addFlight(44, "Indonesia", 105000);
flights.addFlight(45, "Philippines", 108000);
flights.addFlight(46, "Nepal", 68000);
flights.addFlight(47, "Sri Lanka", 75000);
flights.addFlight(48, "Bangladesh", 62000);
flights.addFlight(49, "Afghanistan", 58000);
flights.addFlight(50, "Uzbekistan", 99000);

    

    menu(flights, queue, stack);

    return 0;
}

