#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <stdexcept>
#include <string>
using namespace std;

// Thrown when a buyer tries to order more than what's in stock
class InsufficientStockException : public runtime_error {
public:
    InsufficientStockException(const string& msg) : runtime_error(msg) {}
};

// Thrown when the user enters a listing number that doesn't exist
class InvalidListingException : public runtime_error {
public:
    InvalidListingException(const string& msg) : runtime_error(msg) {}
};

#endif
