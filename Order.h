#ifndef ORDER_H
#define ORDER_H

#include <iostream>
#include <string>
using namespace std;

class Order {
private:
    string buyerName;
    string cropName;
    string farmerName;
    double quantityOrdered;
    double totalAmount;

public:
    Order(string buyer, string crop, string farmer, double qty, double total)
        : buyerName(buyer), cropName(crop), farmerName(farmer),
          quantityOrdered(qty), totalAmount(total) {}

    string getBuyer() const { return buyerName; }
    string getCrop() const { return cropName; }
    string getFarmer() const { return farmerName; }
    double getQuantity() const { return quantityOrdered; }
    double getTotal() const { return totalAmount; }

    void display() const {
        cout << "Buyer: " << buyerName
             << " | Crop: " << cropName
             << " | From Farmer: " << farmerName
             << " | Qty: " << quantityOrdered << " kg"
             << " | Total Paid: Rs " << totalAmount << "\n";
    }
};

#endif
