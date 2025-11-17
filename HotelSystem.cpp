#include "HotelSystem.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <ctime>

using namespace std;

// ---- Helpers ----
bool HotelSystem::parseDate(const string& s, tm& out) const {
    if (s.size() != 10) return false;
    istringstream iss(s);
    int y, m, d; char c1, c2;
    if (!(iss >> y >> c1 >> m >> c2 >> d)) return false;
    if (c1 != '-' || c2 != '-') return false;
    out = tm();
    out.tm_year = y - 1900;
    out.tm_mon = m - 1;
    out.tm_mday = d;
    out.tm_hour = 12;
    return true;
}

bool HotelSystem::overlapDateRanges(const string& a_in, const string& a_out, const string& b_in, const string& b_out) const {
    tm A1 = {}, A2 = {}, B1 = {}, B2 = {};
    if (!parseDate(a_in, A1) || !parseDate(a_out, A2) || !parseDate(b_in, B1) || !parseDate(b_out, B2)) return false;
    time_t tA1 = mktime(&A1), tA2 = mktime(&A2), tB1 = mktime(&B1), tB2 = mktime(&B2);
    return !(tA2 <= tB1 || tA1 >= tB2);
}

int HotelSystem::nightsBetween(const string& ci, const string& co) const {
    tm A = {}, B = {};
    if (!parseDate(ci, A) || !parseDate(co, B)) return 0;
    time_t tA = mktime(&A), tB = mktime(&B);
    double days = difftime(tB, tA) / 86400.0;
    return (int)days;
}

bool HotelSystem::usernameExists(const string& username) const {
    for (const auto& u : users) if (u.username == username) return true;
    return false;
}

Room* HotelSystem::getRoomById(int id) {
    for (auto& r : rooms) if (r.id == id) return &r;
    return nullptr;
}

Booking* HotelSystem::getBookingById(int id) {
    for (auto& b : bookings) if (b.id == id) return &b;
    return nullptr;
}

User* HotelSystem::getUserById(int id) {
    for (auto& u : users) if (u.id == id) return &u;
    return nullptr;
}

RoomType* HotelSystem::getRoomTypeById(int id) {
    for (auto& t : roomTypes) if (t.id == id) return &t;
    return nullptr;
}

// ---- seed data ----
void HotelSystem::seedData() {
    // users: admin, receptionist, plus 2 admins and 2 receps requested, plus guest
    users.push_back({ userSeq++, "admin", "admin123", "admin", "Hotel Admin" });
    users.push_back({ userSeq++, "recept", "recep123", "receptionist", "Front Desk" });
    users.push_back({ userSeq++, "admin1", "111", "admin", "Admin One" });
    users.push_back({ userSeq++, "admin2", "222", "admin", "Admin Two" });
    users.push_back({ userSeq++, "recep1", "333", "receptionist", "Recep One" });
    users.push_back({ userSeq++, "recep2", "444", "receptionist", "Recep Two" });
    users.push_back({ userSeq++, "guest", "000", "guest", "Guest User" });

    // room types
    roomTypes.push_back({ roomTypeSeq++, "Single", "Single bed", 25.0 });
    roomTypes.push_back({ roomTypeSeq++, "Double", "Double bed", 40.0 });
    roomTypes.push_back({ roomTypeSeq++, "Suite", "Suite with living area", 120.0 });

    // seed rooms (you confirmed to seed)
    rooms.push_back({ roomSeq++, "101", 1, 25.0, "Single bed, free WiFi" });
    rooms.push_back({ roomSeq++, "102", 2, 40.0, "Double bed, sea view" });
    rooms.push_back({ roomSeq++, "201", 3, 120.0, "King bed, living area" });
    rooms.push_back({ roomSeq++, "202", 2, 80.0, "Family room" });
}

HotelSystem::HotelSystem()
    : userSeq(1), roomTypeSeq(1), roomSeq(1),
    bookingSeq(1), paymentSeq(1), invoiceSeq(1),
    currentUser(nullptr)
{
    seedData();
}

HotelSystem::~HotelSystem() {}

// ---- Auth ----
User* HotelSystem::registerUser(const string& username, const string& password, const string& name) {
    if (usernameExists(username)) return nullptr;
    users.push_back({ userSeq++, username, password, "guest", name });
    return &users.back();
}

User* HotelSystem::login(const string& username, const string& password) {
    for (auto& u : users) {
        if (u.username == username && u.password == password) {
            currentUser = &u;
            return currentUser;
        }
    }
    return nullptr;
}

void HotelSystem::logout() { currentUser = nullptr; }

bool HotelSystem::resetPassword(const string& username, const string& newPassword) {
    for (auto& u : users) {
        if (u.username == username) { u.password = newPassword; return true; }
    }
    return false;
}

// ---- RoomType & Room management (Admin-only functions enforced in main) ----
RoomType HotelSystem::addRoomType(const string& name, const string& desc, double basePrice) {
    RoomType t = { roomTypeSeq++, name, desc, basePrice };
    roomTypes.push_back(t);
    return t;
}

Room HotelSystem::addRoom(const string& number, int roomTypeId, double pricePerNight, const string& desc) {
    Room r = { roomSeq++, number, roomTypeId, pricePerNight, desc };
    rooms.push_back(r);
    return r;
}

bool HotelSystem::editRoom(int roomId, const string& number, int roomTypeId, double pricePerNight, const string& desc) {
    Room* r = getRoomById(roomId);
    if (!r) return false;
    r->roomNumber = number;
    r->roomTypeId = roomTypeId;
    r->pricePerNight = pricePerNight;
    r->description = desc;
    return true;
}

bool HotelSystem::removeRoom(int roomId) {
    auto it = find_if(rooms.begin(), rooms.end(), [&](const Room& r) { return r.id == roomId; });
    if (it == rooms.end()) return false;
    rooms.erase(it);
    return true;
}

vector<Room> HotelSystem::listRooms() const { return rooms; }

// ---- Search ----
vector<Room> HotelSystem::searchRoomsByDateAndType(const string& ci, const string& co, const string& typeName) const {
    vector<Room> out;
    for (const auto& r : rooms) {
        if (!typeName.empty()) {
            auto tIt = find_if(roomTypes.begin(), roomTypes.end(), [&](const RoomType& t) { return t.id == r.roomTypeId && t.name == typeName; });
            if (tIt == roomTypes.end()) continue;
        }
        bool conflict = false;
        for (const auto& b : bookings) {
            if (b.roomId != r.id) continue;
            if (b.status == "cancelled") continue;
            if (overlapDateRanges(ci, co, b.checkIn, b.checkOut)) { conflict = true; break; }
        }
        if (!conflict) out.push_back(r);
    }
    return out;
}

vector<Room> HotelSystem::searchRoomsByMaxPrice(double maxPrice, const string& ci, const string& co) const {
    vector<Room> out;
    for (const auto& r : rooms) {
        if (r.pricePerNight > maxPrice) continue;
        bool conflict = false;
        for (const auto& b : bookings) {
            if (b.roomId != r.id) continue;
            if (b.status == "cancelled") continue;
            if (overlapDateRanges(ci, co, b.checkIn, b.checkOut)) { conflict = true; break; }
        }
        if (!conflict) out.push_back(r);
    }
    return out;
}

// ---- Booking ----
Booking* HotelSystem::createBooking(int userId, int roomId, const string& ci, const string& co) {
    tm t1 = {}, t2 = {};
    if (!parseDate(ci, t1) || !parseDate(co, t2)) return nullptr;
    if (mktime(&t1) >= mktime(&t2)) return nullptr;

    Room* room = getRoomById(roomId);
    if (!room) return nullptr;

    for (const auto& b : bookings) {
        if (b.roomId != roomId) continue;
        if (b.status == "cancelled") continue;
        if (overlapDateRanges(ci, co, b.checkIn, b.checkOut)) return nullptr;
    }

    int nights = nightsBetween(ci, co);
    if (nights <= 0) return nullptr;

    double total = nights * room->pricePerNight;
    bookings.push_back({ bookingSeq++, userId, roomId, ci, co, total, "booked", false });
    return &bookings.back();
}

Booking* HotelSystem::getBooking(int bookingId) { return getBookingById(bookingId); }

vector<Booking> HotelSystem::listBookingsForUser(int userId) const {
    vector<Booking> out;
    for (const auto& b : bookings) if (b.userId == userId) out.push_back(b);
    return out;
}

vector<Booking> HotelSystem::listAllBookings() const { return bookings; }

bool HotelSystem::cancelBooking(int bookingId) {
    Booking* b = getBookingById(bookingId);
    if (!b) return false;
    if (b->status == "cancelled") return false;
    b->status = "cancelled";
    return true;
}

// deleteBooking: admin-only action (main enforces)
bool HotelSystem::deleteBooking(int bookingId) {
    auto it = find_if(bookings.begin(), bookings.end(), [&](const Booking& b) { return b.id == bookingId; });
    if (it == bookings.end()) return false;
    bookings.erase(it);
    return true;
}

bool HotelSystem::modifyBookingDates(int bookingId, const string& newCI, const string& newCO) {
    Booking* b = getBookingById(bookingId);
    if (!b) return false;

    tm t1 = {}, t2 = {};
    if (!parseDate(newCI, t1) || !parseDate(newCO, t2)) return false;
    if (mktime(&t1) >= mktime(&t2)) return false;

    for (const auto& other : bookings) {
        if (other.id == b->id) continue;
        if (other.roomId != b->roomId) continue;
        if (other.status == "cancelled") continue;
        if (overlapDateRanges(newCI, newCO, other.checkIn, other.checkOut)) return false;
    }

    int nights = nightsBetween(newCI, newCO);
    Room* r = getRoomById(b->roomId);
    if (!r) return false;

    b->checkIn = newCI;
    b->checkOut = newCO;
    b->totalPrice = nights * r->pricePerNight;
    return true;
}

Booking* HotelSystem::confirmPayment(int bookingId, double amount, const string& method, const string& date) {
    Booking* b = getBookingById(bookingId);
    if (!b) return nullptr;
    if (b->paymentConfirmed) return b;
    if (amount < b->totalPrice) return nullptr;
    payments.push_back({ paymentSeq++, bookingId, amount, method, date });
    b->paymentConfirmed = true;
    invoices.push_back({ invoiceSeq++, bookingId, b->totalPrice, date });
    return b;
}

// ---- Staff/Admin ----
User* HotelSystem::addStaff(const string& username, const string& password, const string& name) {
    if (usernameExists(username)) return nullptr;
    users.push_back({ userSeq++, username, password, "receptionist", name });
    return &users.back();
}

// ---- Reports ----
HotelSystem::ReportSummary HotelSystem::reportBookingsSummary() const {
    double revenue = 0; int total = 0;
    for (const auto& b : bookings) {
        if (b.status != "cancelled" && b.paymentConfirmed) revenue += b.totalPrice;
        if (b.status != "cancelled") total++;
    }
    return { revenue, total };
}

// ---- Print utilities ----
void HotelSystem::printRooms() const {
    cout << "\nRooms:\n";
    cout << left << setw(5) << "ID" << setw(8) << "No" << setw(12) << "Type" << setw(10) << "Price" << "Desc\n";
    cout << "-------------------------------------------------\n";
    for (const auto& r : rooms) {
        string tname = "N/A";
        for (const auto& t : roomTypes) if (t.id == r.roomTypeId) { tname = t.name; break; }
        cout << left << setw(5) << r.id << setw(8) << r.roomNumber << setw(12) << tname
            << setw(10) << fixed << setprecision(2) << r.pricePerNight << r.description << "\n";
    }
}

void HotelSystem::printBookingsForUser(int userId) const {
    cout << "\nBookings for user " << userId << ":\n";
    for (const auto& b : bookings) {
        if (b.userId != userId) continue;
        cout << "ID:" << b.id << " Room:" << b.roomId << " " << b.checkIn << "->" << b.checkOut
            << " $" << fixed << setprecision(2) << b.totalPrice << " status:" << b.status
            << " paid:" << (b.paymentConfirmed ? "Y" : "N") << "\n";
    }
}

void HotelSystem::printAllBookings() const {
    cout << "\nAll bookings:\n";
    for (const auto& b : bookings) {
        cout << "ID:" << b.id << " User:" << b.userId << " Room:" << b.roomId
            << " " << b.checkIn << "->" << b.checkOut
            << " $" << fixed << setprecision(2) << b.totalPrice
            << " status:" << b.status << " paid:" << (b.paymentConfirmed ? "Y" : "N") << "\n";
    }
}

void HotelSystem::printUsers() const {
    cout << "\nUsers:\n";
    for (const auto& u : users) {
        cout << "ID:" << u.id << " | " << u.username << " | role:" << u.role << " | name:" << u.name << "\n";
    }
}
