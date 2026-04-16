#include "Date.h"
#include <sstream>
#include <iomanip>
#include <cmath>

Date::Date() throw() : Object(), year(2000), month(1), day(1) {}

Date::Date(unsigned int y, unsigned int m, unsigned int d) throw(std::invalid_argument) : Object() {
    Init(y, m, d);
}

Date::Date(const std::string& dateStr) throw(DateException) : Object() {
    if (dateStr.length() != 10 || dateStr[4] != '.' || dateStr[7] != '.') {
        throw DateException("Invalid string format. Expected YYYY.MM.DD");
    }
    try {
        unsigned int y = std::stoul(dateStr.substr(0, 4));
        unsigned int m = std::stoul(dateStr.substr(5, 2));
        unsigned int d = std::stoul(dateStr.substr(8, 2));
        Init(y, m, d);
    }
    catch (...) {
        throw DateException("Error parsing date parts.");
    }
}

Date::Date(const Date& other) throw() : Object(other), year(other.year), month(other.month), day(other.day) {}

bool Date::isLeapYear(unsigned int y) const throw() {
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

unsigned int Date::daysInMonth(unsigned int y, unsigned int m) const throw() {
    if (m == 2) return isLeapYear(y) ? 29 : 28;
    if (m == 4 || m == 6 || m == 9 || m == 11) return 30;
    return 31;
}

int Date::toDays() const throw() {
    int y = year, m = month;
    if (m <= 2) { y--; m += 12; }
    return 365 * y + y / 4 - y / 100 + y / 400 + (153 * m + 8) / 5 + day;
}

void Date::fromDays(int days) throw() {
    int y = (10000 * days + 14780) / 3652425;
    int ddd = days - (365 * y + y / 4 - y / 100 + y / 400);
    if (ddd < 0) { y--; ddd = days - (365 * y + y / 4 - y / 100 + y / 400); }
    int mi = (100 * ddd + 52) / 3060;
    int mm = (mi + 2) % 12 + 1;
    y = y + (mi + 2) / 12;
    int dd = ddd - (mi * 306 + 5) / 10 + 1;
    year = y; month = mm; day = dd;
}

void Date::Init(unsigned int y, unsigned int m, unsigned int d) throw(std::invalid_argument) {
    if (y == 0 || m == 0 || m > 12 || d == 0 || d > daysInMonth(y, m)) {
        throw std::invalid_argument("Invalid date parameters.");
    }
    year = y; month = m; day = d;
}

void Date::setYear(unsigned int y) throw(std::invalid_argument) { Init(y, month, day); }
void Date::setMonth(unsigned int m) throw(std::invalid_argument) { Init(year, m, day); }
void Date::setDay(unsigned int d) throw(std::invalid_argument) { Init(year, month, d); }

void Date::Read() throw(std::invalid_argument) {
    std::cin >> *this;
}

void Date::Display() const throw() {
    std::cout << toString() << std::endl;
}

std::string Date::toString() const throw() {
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(4) << year << "." << std::setw(2) << month << "." << std::setw(2) << day;
    return oss.str();
}

bool Date::checkLeapYear() const throw() { return isLeapYear(year); }
int Date::daysBetween(const Date& other) const throw() { return std::abs(toDays() - other.toDays()); }

Date& Date::operator=(const Date& other) throw() {
    if (this != &other) {
        Object::operator=(other);
        year = other.year;
        month = other.month;
        day = other.day;
    }
    return *this;
}

Date operator+(const Date& d, int days) throw() {
    Date result;
    result.fromDays(d.toDays() + days);
    return result;
}

Date operator-(const Date& d, int days) throw(DateException) {
    int current = d.toDays();
    if (current <= days) throw DateException("Resulting date would be non-positive.");
    Date result;
    result.fromDays(current - days);
    return result;
}

bool operator==(const Date& d1, const Date& d2) throw() { return d1.toDays() == d2.toDays(); }
bool operator<(const Date& d1, const Date& d2) throw() { return d1.toDays() < d2.toDays(); }
bool operator>(const Date& d1, const Date& d2) throw() { return d1.toDays() > d2.toDays(); }

Date::operator std::string() const throw() { return toString(); }

std::istream& operator>>(std::istream& is, Date& d) throw(std::invalid_argument) {
    std::string dateStr;
    is >> dateStr;
    try {
        Date temp(dateStr);
        d = temp;
    }
    catch (...) {
        throw std::invalid_argument("Input format error. Expected YYYY.MM.DD");
    }
    return is;
}

std::ostream& operator<<(std::ostream& os, const Date& d) throw() {
    os << d.toString();
    return os;
}