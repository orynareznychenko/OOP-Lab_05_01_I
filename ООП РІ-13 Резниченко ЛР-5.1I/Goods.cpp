#include "Goods.h"
#include <sstream>

Goods::Goods() throw() : Date(), name("Unknown"), registrationDate(), price(0.0), quantity(0), invoiceNumber("0") {}

Goods::Goods(const std::string& n, const Date& regDate, double p, int q, const std::string& inv,
    unsigned int arrY, unsigned int arrM, unsigned int arrD) throw(GoodsException*, std::invalid_argument) {
    Init(n, regDate, p, q, inv, arrY, arrM, arrD);
}

Goods::Goods(const std::string& initStr) throw(GoodsException*, DateException) {
    std::stringstream ss(initStr);
    std::string n, regStr, pStr, qStr, inv, arrStr;
    std::getline(ss, n, ';');
    std::getline(ss, regStr, ';');
    std::getline(ss, pStr, ';');
    std::getline(ss, qStr, ';');
    std::getline(ss, inv, ';');
    std::getline(ss, arrStr, ';');

    if (n.empty() || pStr.empty() || qStr.empty()) throw new GoodsException("Invalid initialization string.");
    try {
        registrationDate = Date(regStr);
        Date arrDate(arrStr);
        Init(n, registrationDate, std::stod(pStr), std::stoi(qStr), inv, arrDate.getYear(), arrDate.getMonth(), arrDate.getDay());
    }
    catch (...) { throw; }
}

Goods::Goods(const Goods& other) throw() : Date(other), name(other.name), registrationDate(other.registrationDate),
price(other.price), quantity(other.quantity), invoiceNumber(other.invoiceNumber) {
}

void Goods::Init(const std::string& n, const Date& regDate, double p, int q, const std::string& inv,
    unsigned int arrY, unsigned int arrM, unsigned int arrD) throw(GoodsException*, std::invalid_argument) {
    if (p < 0.0) throw new GoodsException("Price cannot be negative.");
    if (q < 0) throw new GoodsException("Quantity cannot be negative.");
    if (n.empty() || inv.empty()) throw new GoodsException("Fields cannot be empty.");

    Date arrival(arrY, arrM, arrD);
    if (regDate > arrival) throw new GoodsException("Registration date cannot be after arrival date.");

    Date::Init(arrY, arrM, arrD);
    name = n;
    registrationDate = regDate;
    price = p;
    quantity = q;
    invoiceNumber = inv;
}

void Goods::setName(const std::string& n) throw(GoodsException*) {
    if (n.empty()) throw new GoodsException("Empty name.");
    name = n;
}

void Goods::setPrice(double p) throw(GoodsException*) {
    if (p < 0) throw new GoodsException("Negative price.");
    price = p;
}

void Goods::setQuantity(int q) throw(GoodsException*) {
    if (q < 0) throw new GoodsException("Negative quantity.");
    quantity = q;
}

void Goods::setInvoiceNumber(const std::string& inv) throw(GoodsException*) {
    if (inv.empty()) throw new GoodsException("Empty invoice.");
    invoiceNumber = inv;
}

void Goods::Read() throw(GoodsException*, std::invalid_argument) {
    std::cin >> *this;
}

std::istream& operator>>(std::istream& is, Goods& g) throw(GoodsException*, std::invalid_argument) {
    std::string n, inv;
    double p;
    int q;
    Date rd, ad;
    try {
        std::cout << "Name: "; is >> n;
        std::cout << "Registration Date (YYYY.MM.DD): "; is >> rd;
        std::cout << "Price: "; is >> p;
        std::cout << "Quantity: "; is >> q;
        std::cout << "Invoice: "; is >> inv;
        std::cout << "Arrival Date (YYYY.MM.DD): "; is >> ad;
        g.Init(n, rd, p, q, inv, ad.getYear(), ad.getMonth(), ad.getDay());
    }
    catch (...) { throw; }
    return is;
}

void Goods::Display() const throw() {
    std::cout << "Product: " << name << " | Invoice: " << invoiceNumber << "\n"
        << "Reg Date: " << registrationDate.toString() << " | Arrival: " << Date::toString() << "\n"
        << "Price: " << price << " | Qty: " << quantity << " | Total: " << calculateTotalValue() << "\n";
}

std::string Goods::toString() const throw() {
    return std::to_string(calculateTotalValue());
}

void Goods::changePrice(double newPrice) throw(GoodsException*) {
    setPrice(newPrice);
}

void Goods::changeQuantity(int delta) throw(GoodsException*) {
    if (quantity + delta < 0) throw new GoodsException("Resulting qty < 0");
    quantity += delta;
}

double Goods::calculateTotalValue() const throw() {
    return price * quantity;
}

int Goods::calculateStoragePeriod() const throw() {
    return Date::daysBetween(registrationDate);
}

Goods& Goods::operator=(const Goods& other) throw() {
    if (this != &other) {
        Date::operator=(other);
        name = other.name;
        registrationDate = other.registrationDate;
        price = other.price;
        quantity = other.quantity;
        invoiceNumber = other.invoiceNumber;
    }
    return *this;
}

Goods& Goods::operator++() throw() {
    ++quantity;
    return *this;
}

Goods Goods::operator++(int) throw() {
    Goods t(*this);
    ++quantity;
    return t;
}

Goods& Goods::operator--() throw(GoodsException*) {
    if (quantity == 0) throw new GoodsException("Cannot decrement zero qty.");
    --quantity;
    return *this;
}

Goods Goods::operator--(int) throw(GoodsException*) {
    Goods t(*this);
    --(*this);
    return t;
}

Goods::operator std::string() const throw() {
    return toString();
}

std::ostream& operator<<(std::ostream& os, const Goods& g) throw() {
    g.Display();
    return os;
}