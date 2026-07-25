#ifndef MARKETPLACE_H
#define MARKETPLACE_H

#include "Produce.h"
#include "Order.h"
#include <vector>
#include <string>

class Marketplace {
private:
    vector<Produce> listings;
    vector<Order> orders;
    const string dataFile = "produce_data.txt";
    const string orderFile = "orders_data.txt";

public:
    void addProduce();                            // prompts user, adds a listing (validated)
    void displayAll() const;                       // shows every listing
    void displayAllIndexed() const;                 // shows listings numbered, for edit/delete/order
    void searchByCrop(const string& crop) const;   // filter by crop name
    void searchByLocation(const string& loc) const; // filter by location
    void sortByPrice();                             // sorts listings ascending by price
    void showPriceStats(const string& crop) const;  // min/max/avg price for a crop

    void editListing();     // pick a listing by number, update its fields
    void deleteListing();   // pick a listing by number, remove it

    void placeOrder();               // buyer picks a listing, buys quantity, stock reduces
    void viewOrderHistory() const;   // shows all past orders

    void saveToFile() const;   // writes all listings to produce_data.txt
    void loadFromFile();       // reads listings back on startup
    void saveOrders() const;   // writes all orders to orders_data.txt
    void loadOrders();         // reads orders back on startup
};

#endif
