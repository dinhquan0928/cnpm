#ifndef HOTELSYSTEM_H
#define HOTELSYSTEM_H

#include <string>
#include <vector>

using namespace std;

// Models
struct User {
    int id;
    string username;
    string password;
    string role; // "guest", "receptionist", "admin"
    string name;
};

struct RoomType {
    int id;
    string name;
    string description;
    double basePrice;
};

struct Room {
    int id;
    string roomNumber;
    int roomTypeId;
    double pricePerNight;
    string description;
};

struct Booking {
    int id;
    int userId;
    int roomId;
    string checkIn;   // YYYY-MM-DD
    string checkOut;  // YYYY-MM-DD
    double totalPrice;
    string status; // "booked", "cancelled", "checked_in", "checked_out"
    bool paymentConfirmed;
};

struct Payment {
    int id;
    int bookingId;
    double amount;
    string method;
    string date;
};

struct Invoice {
    int id;
    int bookingId;
    double total;
    string issueDate;
};

class HotelSystem {
private:
    vector<User> users;
    vector<RoomType> roomTypes;
    vector<Room> rooms;
    vector<Booking> bookings;
    vector<Payment> payments;
    vector<Invoice> invoices;

    int userSeq;
    int roomTypeSeq;
    int roomSeq;
    int bookingSeq;
    int paymentSeq;
    int invoiceSeq;

    User* currentUser;

    // helpers
    bool usernameExists(const string& username) const;
    bool parseDate(const string& s, tm& out) const;
    bool overlapDateRanges(const string& a_in, const string& a_out, const string& b_in, const string& b_out) const;
    int nightsBetween(const string& ci, const string& co) const;
    Room* getRoomById(int id);
    Booking* getBookingById(int id);
    User* getUserById(int id);
    RoomType* getRoomTypeById(int id);

    void seedData();

public:
    HotelSystem();
    ~HotelSystem();

    // Auth
    User* registerUser(const string& username, const string& password, const string& name = "");
    User* login(const string& username, const string& password);
    void logout();
    bool resetPassword(const string& username, const string& newPassword);

    // RoomType & Room management
    RoomType addRoomType(const string& name, const string& desc, double basePrice);
    Room addRoom(const string& number, int roomTypeId, double pricePerNight, const string& desc = "");
    bool editRoom(int roomId, const string& number, int roomTypeId, double pricePerNight, const string& desc);
    bool removeRoom(int roomId);
    vector<Room> listRooms() const;

    // Search
    vector<Room> searchRoomsByDateAndType(const string& ci, const string& co, const string& typeName = "") const;
    vector<Room> searchRoomsByMaxPrice(double maxPrice, const string& ci, const string& co) const;

    // Booking
    Booking* createBooking(int userId, int roomId, const string& ci, const string& co);
    Booking* getBooking(int bookingId);
    vector<Booking> listBookingsForUser(int userId) const;
    vector<Booking> listAllBookings() const;
    bool cancelBooking(int bookingId);
    bool deleteBooking(int bookingId); // admin-only action
    bool modifyBookingDates(int bookingId, const string& newCI, const string& newCO);
    Booking* confirmPayment(int bookingId, double amount, const string& method, const string& date);

    // Staff/Admin
    User* addStaff(const string& username, const string& password, const string& name);

    // Reports
    struct ReportSummary {
        double totalRevenue;
        int totalBookings;
    };
    ReportSummary reportBookingsSummary() const;

    // Utilities / prints
    User* getCurrentUser() const { return currentUser; }
    void printRooms() const;
    void printBookingsForUser(int userId) const;
    void printAllBookings() const;
    void printUsers() const;
};

#endif // HOTELSYSTEM_H
