#ifndef PRODUCE_H
#define PRODUCE_H

#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include "Exceptions.h"
using namespace std;

class Produce {
private:
    string cropName;
    string farmerName;
    string location;
    double quantityKg;
    double pricePerKg;

public:
    Produce(string crop, string farmer, string loc, double qty, double price)
        : cropName(crop), farmerName(farmer), location(loc),
          quantityKg(qty), pricePerKg(price) {}

    // Getters
    string getCrop() const { return cropName; }
    string getFarmer() const { return farmerName; }
    string getLocation() const { return location; }
    double getQuantity() const { return quantityKg; }
    double getPrice() const { return pricePerKg; }

    // Setters (needed for editing listings)
    void setCrop(const string& c) { cropName = c; }
    void setFarmer(const string& f) { farmerName = f; }
    void setLocation(const string& l) { location = l; }
    void setQuantity(double q) { quantityKg = q; }
    void setPrice(double p) { pricePerKg = p; }

    // Reduces quantity when an order is placed. Throws if not enough stock.
    void reduceQuantity(double amount) {
        if (amount > quantityKg) {
            ostringstream msg;
            msg << fixed << setprecision(2);
            msg << "Only " << quantityKg << " kg of " << cropName
                << " available, but " << amount << " kg was requested.";
            throw InsufficientStockException(msg.str());
        }
        quantityKg -= amount;
    }

    void display() const {
        cout << "Crop: " << cropName
             << " | Farmer: " << farmerName
             << " | Location: " << location
             << " | Qty: " << quantityKg << " kg"
             << " | Price: Rs " << pricePerKg << "/kg\n";
    }
};

#endif
