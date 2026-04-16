#pragma once
#include <iostream>
#include <string>
#include <stdexcept>
#include "Exceptions.h"
#include "Object.h"

class Date : public Object {
private:
    unsigned int year;
    unsigned int month;
    unsigned int day;

    bool isLeapYear(unsigned int y) const throw();
    unsigned int daysInMonth(unsigned int y, unsigned int m) const throw();
    int toDays() const throw();
    void fromDays(int days) throw();

public:
    Date() throw();
    Date(unsigned int y, unsigned int m, unsigned int d) throw(std::invalid_argument);
    Date(const std::string& dateStr) throw(DateException);
    Date(const Date& other) throw();

    unsigned int getYear() const throw() { return year; }
    unsigned int getMonth() const throw() { return month; }
    unsigned int getDay() const throw() { return day; }

    void setYear(unsigned int y) throw(std::invalid_argument);
    void setMonth(unsigned int m) throw(std::invalid_argument);
    void setDay(unsigned int d) throw(std::invalid_argument);

    void Init(unsigned int y, unsigned int m, unsigned int d) throw(std::invalid_argument);
    void Read() throw(std::invalid_argument);
    void Display() const throw();
    std::string toString() const throw();

    bool checkLeapYear() const throw();
    int daysBetween(const Date& other) const throw();

    Date& operator=(const Date& other) throw();
    operator std::string() const throw();

    friend Date operator+(const Date& d, int days) throw();
    friend Date operator-(const Date& d, int days) throw(DateException);
    friend bool operator==(const Date& d1, const Date& d2) throw();
    friend bool operator<(const Date& d1, const Date& d2) throw();
    friend bool operator>(const Date& d1, const Date& d2) throw();

    friend std::istream& operator>>(std::istream& is, Date& d) throw(std::invalid_argument);
    friend std::ostream& operator<<(std::ostream& os, const Date& d) throw();
};