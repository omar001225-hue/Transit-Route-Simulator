/* * Project: Smart Transit Simulation System
 * Author: Muhammed Umar  
 * Concept: Implementation of a city-wide bus transit system using advanced Data Structures.
 * Logic: Doubly Linked Lists (Stations), Circular Lists (Buses), and Singly Linked Lists (Passengers).
 */

#include <iostream>
#include <string>

using namespace std;

// --- Node for Passenger Linked List ---
class Passenger_node {
public:
    int pass_no;
    Passenger_node* next_pass;

    Passenger_node(int n) {
        pass_no = n;
        next_pass = nullptr;
    }
};

// --- Singly Linked List for Passengers ---
class Passenger {
public:
    Passenger_node* passenger_head;
    Passenger_node* passenger_tail;

    Passenger() {
        passenger_tail = passenger_head = nullptr;
    }

    void insertpass(int num) {
        Passenger_node* p = new Passenger_node(num);
        if (passenger_head == nullptr) {
            passenger_head = passenger_tail = p;
        } else {
            passenger_tail->next_pass = p;
            passenger_tail = p;
        }
    }
};

// --- Node for Station Linked List (Doubly) ---
class Station_node {
public:
    int ID;
    string station_name;
    Station_node *next, *prev;
    int open_time, close_time;
    int er_travel_time;
    Passenger* passonstation;

    Station_node(int id, string name, int open, int close) {
        ID = id;
        station_name = name;
        next = prev = nullptr;
        open_time = open;
        close_time = close;
        passonstation = nullptr;
        er_travel_time = 200; // Default traversal time for Express
    }
};

// --- Base Class for Route Management ---
class Station_routes {
protected:
    Station_node *sr_head, *sr_tail;
    Station_node *er_head, *er_tail;

public:
    Station_routes() {
        sr_head = sr_tail = er_head = er_tail = nullptr;
    }

    bool isExpress(string name) {
        // Generalized Express Hubs
        return (name == "Central" || name == "North Station" || name == "East Gate" || 
                name == "West Terminal" || name == "Airport Hub" || name == "University Hub");
    }

    void addStation(int id, string name, int open, int close) {
        Station_node* newstation = new Station_node(id, name, open, close);

        // Standard Route (SR-02) Insertion Logic
        if (sr_head == nullptr) {
            sr_head = sr_tail = newstation;
        } else if (id < sr_head->ID) {
            newstation->next = sr_head;
            sr_head->prev = newstation;
            sr_head = newstation;
        } else {
            Station_node* temp = sr_head;
            while (temp->next != nullptr && temp->next->ID < id) temp = temp->next;
            
            if (temp->next == nullptr) {
                temp->next = newstation;
                newstation->prev = temp;
                sr_tail = newstation;
            } else {
                newstation->next = temp->next;
                newstation->prev = temp;
                temp->next->prev = newstation;
                temp->next = newstation;
            }
        }

        // Initialize Passenger Queue
        Passenger* people = new Passenger();
        newstation->passonstation = people;

        // Express Route (ER-01) Insertion Logic
        if (isExpress(name)) {
            Station_node* er_station = new Station_node(id, name, open, close);
            if (er_head == nullptr) {
                er_head = er_tail = er_station;
            } else {
                er_tail->next = er_station;
                er_station->prev = er_tail;
                er_tail = er_station;
            }
        }
    }

    void removestation(int id) {
        if (sr_head == nullptr) return;

        Station_node* temp = sr_head;
        while (temp != nullptr && temp->ID != id) temp = temp->next;
        if (temp == nullptr) return;

        // Reconnect SR pointers
        if (temp->prev) temp->prev->next = temp->next;
        else sr_head = temp->next;

        if (temp->next) temp->next->prev = temp->prev;
        else sr_tail = temp->prev;

        delete temp;
        cout << "Station " << id << " removed successfully." << endl;
    }

    void displayFullMap() {
        Station_node* temp = sr_head;
        cout << "\n--- Full Route Map (Standard) ---" << endl;
        while (temp != nullptr) {
            cout << "[" << temp->ID << "] " << temp->station_name 
                 << " (" << temp->open_time << ":00 - " << temp->close_time << ":00)";
            
            // Check Express availability
            Station_node* etemp = er_head;
            bool found = false;
            while(etemp) {
                if(etemp->ID == temp->ID) { found = true; break; }
                etemp = etemp->next;
            }
            if(found) cout << " [ER Supported]";
            
            temp = temp->next;
            if(temp) cout << " <--> ";
        }
        cout << endl;
    }
};

// --- Bus Management ---
class Bus_node {
public:
    string type;
    Station_node *to, *from;
    Bus_node *n, *p;

    Bus_node(string t) {
        type = t;
        to = from = nullptr;
        n = p = nullptr;
    }
};

class User {
public:
    Station_node* stand_point;
    string user_bus, dir;
    int time_t;

    User(Station_node* s, string b, string d, int t) 
        : stand_point(s), user_bus(b), dir(d), time_t(t) {}
};

// --- Main Simulation Class ---
class BusSimulation : public Station_routes {
public:
    Bus_node *b_head, *b_tail;

    BusSimulation() : b_head(nullptr), b_tail(nullptr) {}

    Station_node* get_sr_head() { return sr_head; }

    int calculateTravelTime(string from, string to, string busType) {
        int count = 0;
        Station_node* temp = sr_head;
        while (temp && temp->station_name != from) temp = temp->next;
        while (temp && temp->station_name != to) {
            count++;
            temp = temp->next;
        }
        return (busType == "ER-01") ? count * 100 : count * 137;
    }

    void meetUpSimulation(User& A, User& B) {
        int closing_time = 22 * 3600; // 10:00 PM in seconds
        while (A.time_t <= closing_time && B.time_t <= closing_time) {
            if (A.stand_point == B.stand_point && A.time_t == B.time_t) {
                cout << "Users meet at " << A.stand_point->station_name << " at " << A.time_t << "s" << endl;
                return;
            }
            // Logic to advance A and B...
            // (Simplified for brevity)
            break;
        }
        cout << "They never meet within operating hours." << endl;
    }
};

int main() {
    BusSimulation sys;
    int choice, id, open, close;
    string name;

    do {
        cout << "\n==========================================" << endl;
        cout << "   SMART TRANSIT SYSTEM SIMULATOR   " << endl;
        cout << "==========================================" << endl;
        cout << "1. Add Station\n2. Remove Station\n3. View Full Map\n0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "ID: "; cin >> id;
                cout << "Name: "; cin.ignore(); getline(cin, name);
                cout << "Open (hr): "; cin >> open;
                cout << "Close (hr): "; cin >> close;
                sys.addStation(id, name, open, close);
                break;
            case 2:
                cout << "ID to remove: "; cin >> id;
                sys.removestation(id);
                break;
            case 3:
                sys.displayFullMap();
                break;
            case 0:
                cout << "Shutting down system..." << endl;
                break;
            default:
                cout << "Invalid Option." << endl;
        }
    } while (choice != 0);

    return 0;

}
