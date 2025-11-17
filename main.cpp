#include <iostream>
#include <string>
#include <limits>
#include "HotelSystem.h"

using namespace std;

static string inputLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    if (s.size() == 0) getline(cin, s);
    return s;
}

static int inputInt(const string& prompt) {
    cout << prompt;
    int x;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid. " << prompt;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

int main() {
    HotelSystem hs;
    cout << "=== Hotel Booking System (Option1 roles) ===\n";

    while (true) {
        cout << "\n--- Main Menu ---\n";
        cout << "1) Register (Guest)\n";
        cout << "2) Login\n";
        cout << "3) Reset password\n";
        cout << "0) Exit\n";
        int choice = inputInt("Choose: ");

        if (choice == 0) break;

        if (choice == 1) {
            string username, password, name;
            cout << "Username: "; cin >> username;
            cout << "Password: "; cin >> password;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Full name (optional): "; getline(cin, name);
            User* u = hs.registerUser(username, password, name);
            if (!u) cout << "Username exists.\n"; else cout << "Registered. ID=" << u->id << "\n";
        }
        else if (choice == 2) {
            string username, password;
            cout << "Username: "; cin >> username;
            cout << "Password: "; cin >> password;
            User* u = hs.login(username, password);
            if (!u) { cout << "Login failed.\n"; continue; }
            cout << "Login success. Role: " << u->role << "\n";

            // ADMIN menu (Admin has room management, view bookings, delete booking)
            if (u->role == "admin") {
                while (true) {
                    cout << "\n--- Admin Menu ---\n";
                    cout << "1) List rooms\n";
                    cout << "2) Add room\n";
                    cout << "3) Edit room\n";
                    cout << "4) Remove room\n";
                    cout << "5) Search room by price\n";
                    cout << "6) Search room by type\n";
                    cout << "7) View all bookings\n";
                    cout << "8) Delete booking\n";
                    cout << "9) List users\n";
                    cout << "0) Logout\n";
                    int ch = inputInt("Choose: ");
                    if (ch == 0) { hs.logout(); break; }
                    if (ch == 1) hs.printRooms();
                    else if (ch == 2) {
                        string num, desc; int typeId; double price;
                        cout << "Number: "; cin >> num;
                        cout << "TypeId: "; cin >> typeId;
                        cout << "Price: "; cin >> price; cin.ignore();
                        cout << "Desc: "; getline(cin, desc);
                        Room r = hs.addRoom(num, typeId, price, desc);
                        cout << "Added room ID " << r.id << "\n";
                    }
                    else if (ch == 3) {
                        int rid; cout << "Room ID: "; cin >> rid;
                        string num, desc; int typeId; double price;
                        cout << "Number: "; cin >> num;
                        cout << "TypeId: "; cin >> typeId;
                        cout << "Price: "; cin >> price; cin.ignore();
                        cout << "Desc: "; getline(cin, desc);
                        if (hs.editRoom(rid, num, typeId, price, desc)) cout << "Edited.\n"; else cout << "Not found.\n";
                    }
                    else if (ch == 4) {
                        int rid; cout << "Room ID to remove: "; cin >> rid;
                        if (hs.removeRoom(rid)) cout << "Removed.\n"; else cout << "Not found.\n";
                    }
                    else if (ch == 5) {
                        string ci, co; double maxP;
                        cout << "Check-in: "; cin >> ci;
                        cout << "Check-out: "; cin >> co;
                        cout << "Max price: "; cin >> maxP;
                        auto res = hs.searchRoomsByMaxPrice(maxP, ci, co);
                        if (res.empty()) cout << "No rooms.\n"; else for (auto& r : res) cout << "ID " << r.id << " No " << r.roomNumber << " Price " << r.pricePerNight << "\n";
                    }
                    else if (ch == 6) {
                        string ci, co, type;
                        cout << "Check-in: "; cin >> ci;
                        cout << "Check-out: "; cin >> co; cin.ignore();
                        cout << "Type: "; getline(cin, type);
                        auto res = hs.searchRoomsByDateAndType(ci, co, type);
                        if (res.empty()) cout << "No rooms.\n"; else for (auto& r : res) cout << "ID " << r.id << " No " << r.roomNumber << " TypeId " << r.roomTypeId << "\n";
                    }
                    else if (ch == 7) {
                        hs.printAllBookings();
                    }
                    else if (ch == 8) {
                        int bid; cout << "Booking ID to delete: "; cin >> bid;
                        if (hs.deleteBooking(bid)) cout << "Deleted booking.\n"; else cout << "Not found.\n";
                    }
                    else if (ch == 9) {
                        hs.printUsers();
                    }
                    else cout << "Invalid.\n";
                }
            }

            // RECEPTIONIST menu (create/cancel booking, search, view)
            else if (u->role == "receptionist") {
                while (true) {
                    cout << "\n--- Receptionist Menu ---\n";
                    cout << "1) List rooms\n";
                    cout << "2) Create booking\n";
                    cout << "3) Cancel booking\n";
                    cout << "4) Modify booking\n";
                    cout << "5) Search room by price\n";
                    cout << "6) Search room by type\n";
                    cout << "7) View all bookings\n";
                    cout << "0) Logout\n";
                    int ch = inputInt("Choose: ");
                    if (ch == 0) { hs.logout(); break; }
                    if (ch == 1) hs.printRooms();
                    else if (ch == 2) {
                        int guestId, rid; string ci, co;
                        cout << "Guest user ID (enter your guest id or created guest): "; cin >> guestId;
                        cout << "Room ID: "; cin >> rid;
                        cout << "Check-in: "; cin >> ci;
                        cout << "Check-out: "; cin >> co;
                        Booking* b = hs.createBooking(guestId, rid, ci, co);
                        if (!b) cout << "Booking failed.\n"; else cout << "Created booking ID " << b->id << " Total $" << b->totalPrice << "\n";
                    }
                    else if (ch == 3) {
                        int bid; cout << "Booking ID to cancel: "; cin >> bid;
                        if (hs.cancelBooking(bid)) cout << "Cancelled.\n"; else cout << "Failed.\n";
                    }
                    else if (ch == 4) {
                        int bid; string nci, nco;
                        cout << "Booking ID: "; cin >> bid;
                        cout << "New check-in: "; cin >> nci;
                        cout << "New check-out: "; cin >> nco;
                        if (hs.modifyBookingDates(bid, nci, nco)) cout << "Modified.\n"; else cout << "Modify failed.\n";
                    }
                    else if (ch == 5) {
                        string ci, co; double maxP;
                        cout << "Check-in: "; cin >> ci;
                        cout << "Check-out: "; cin >> co;
                        cout << "Max price: "; cin >> maxP;
                        auto res = hs.searchRoomsByMaxPrice(maxP, ci, co);
                        if (res.empty()) cout << "No rooms.\n"; else for (auto& r : res) cout << "ID " << r.id << " No " << r.roomNumber << " Price " << r.pricePerNight << "\n";
                    }
                    else if (ch == 6) {
                        string ci, co, type;
                        cout << "Check-in: "; cin >> ci;
                        cout << "Check-out: "; cin >> co; cin.ignore();
                        cout << "Type: "; getline(cin, type);
                        auto res = hs.searchRoomsByDateAndType(ci, co, type);
                        if (res.empty()) cout << "No rooms.\n"; else for (auto& r : res) cout << "ID " << r.id << " No " << r.roomNumber << " TypeId " << r.roomTypeId << "\n";
                    }
                    else if (ch == 7) hs.printAllBookings();
                    else cout << "Invalid.\n";
                }
            }

            // GUEST menu (view/search/create booking)
            else if (u->role == "guest") {
                while (true) {
                    cout << "\n--- Guest Menu ---\n";
                    cout << "1) List rooms\n";
                    cout << "2) Search rooms by date/type\n";
                    cout << "3) Search rooms by max price\n";
                    cout << "4) Create booking\n";
                    cout << "5) My bookings\n";
                    cout << "6) Cancel my booking\n";
                    cout << "0) Logout\n";
                    int ch = inputInt("Choose: ");
                    if (ch == 0) { hs.logout(); break; }
                    if (ch == 1) hs.printRooms();
                    else if (ch == 2) {
                        string ci, co, type; cout << "Check-in: "; cin >> ci; cout << "Check-out: "; cin >> co; cin.ignore();
                        cout << "Type (or empty): "; getline(cin, type);
                        auto res = hs.searchRoomsByDateAndType(ci, co, type);
                        if (res.empty()) cout << "No rooms.\n"; else for (auto& r : res) cout << "ID " << r.id << " No " << r.roomNumber << " Price " << r.pricePerNight << "\n";
                    }
                    else if (ch == 3) {
                        string ci, co; double maxP;
                        cout << "Check-in: "; cin >> ci; cout << "Check-out: "; cin >> co; cout << "Max price: "; cin >> maxP;
                        auto res = hs.searchRoomsByMaxPrice(maxP, ci, co);
                        if (res.empty()) cout << "No rooms.\n"; else for (auto& r : res) cout << "ID " << r.id << " No " << r.roomNumber << " Price " << r.pricePerNight << "\n";
                    }
                    else if (ch == 4) {
                        int rid; string ci, co;
                        cout << "Room ID: "; cin >> rid;
                        cout << "Check-in: "; cin >> ci;
                        cout << "Check-out: "; cin >> co;
                        Booking* b = hs.createBooking(u->id, rid, ci, co);
                        if (!b) cout << "Booking failed.\n"; else cout << "Created booking ID " << b->id << "\n";
                    }
                    else if (ch == 5) hs.printBookingsForUser(u->id);
                    else if (ch == 6) {
                        int bid; cout << "Booking ID to cancel: "; cin >> bid;
                        Booking* bb = hs.getBooking(bid);
                        if (!bb) { cout << "Booking not found.\n"; }
                        else if (bb->userId != u->id) { cout << "You can only cancel your own booking.\n"; }
                        else if (hs.cancelBooking(bid)) cout << "Cancelled.\n"; else cout << "Cancel failed.\n";
                    }
                    else cout << "Invalid.\n";
                }
            }
            else {
                cout << "Unknown role.\n";
                hs.logout();
            }
        }
        else if (choice == 3) {
            string username, newpw;
            cout << "Username to reset: "; cin >> username;
            cout << "New password: "; cin >> newpw;
            if (hs.resetPassword(username, newpw)) cout << "Password reset.\n"; else cout << "User not found.\n";
        }
        else {
            cout << "Invalid.\n";
        }
    }

    cout << "Goodbye!\n";
    return 0;
}
