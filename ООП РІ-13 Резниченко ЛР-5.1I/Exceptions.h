#pragma once
#include <exception>
#include <string>
#include <stdexcept>

class DateException : public std::exception {
private:
    std::string message;
public:
    explicit DateException(const std::string& msg) : message(msg) {}
    virtual const char* what() const throw() {
        return message.c_str();
    }
    virtual ~DateException() throw() {}
};

class GoodsException {
private:
    std::string message;
public:
    explicit GoodsException(const std::string& msg) : message(msg) {}
    std::string getMessage() const throw() {
        return message;
    }
};