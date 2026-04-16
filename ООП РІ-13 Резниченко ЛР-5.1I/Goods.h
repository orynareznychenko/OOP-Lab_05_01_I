#pragma once
#include "Date.h"
#include <string>

class Goods : public Date {
private:
    std::string name;
    Date registrationDate;
    double price;
    int quantity;
    std::string invoiceNumber;

public:
    Goods() throw();
    Goods(const std::string& n, const Date& regDate, double p, int q, const std::string& inv,
        unsigned int arrY, unsigned int arrM, unsigned int arrD) throw(GoodsException*, std::invalid_argument);
    Goods(const std::string& initStr) throw(GoodsException*, DateException);
    Goods(const Goods& other) throw();

    void Init(const std::string& n, const Date& regDate, double p, int q, const std::string& inv,
        unsigned int arrY, unsigned int arrM, unsigned int arrD) throw(GoodsException*, std::invalid_argument);

    std::string getName() const throw() { return name; }
    Date getRegistrationDate() const throw() { return registrationDate; }
    double getPrice() const throw() { return price; }
    int getQuantity() const throw() { return quantity; }
    std::string getInvoiceNumber() const throw() { return invoiceNumber; }

    void setName(const std::string& n) throw(GoodsException*);
    void setPrice(double p) throw(GoodsException*);
    void setQuantity(int q) throw(GoodsException*);
    void setInvoiceNumber(const std::string& inv) throw(GoodsException*);

    void Read() throw(GoodsException*, std::invalid_argument);
    void Display() const throw();
    std::string toString() const throw();

    void changePrice(double newPrice) throw(GoodsException*);
    void changeQuantity(int delta) throw(GoodsException*);
    double calculateTotalValue() const throw();
    int calculateStoragePeriod() const throw();

    Goods& operator=(const Goods& other) throw();
    Goods& operator++() throw();
    Goods operator++(int) throw();
    Goods& operator--() throw(GoodsException*);
    Goods operator--(int) throw(GoodsException*);
    operator std::string() const throw();

    friend std::istream& operator>>(std::istream& is, Goods& g) throw(GoodsException*, std::invalid_argument);
    friend std::ostream& operator<<(std::ostream& os, const Goods& g) throw();
};