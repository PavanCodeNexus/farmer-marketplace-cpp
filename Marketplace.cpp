#include "Marketplace.h"
#include "Exceptions.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <limits>
#include <stdexcept>
using namespace std;

// ---------- Helpers ----------

// Convert string to lowercase for case-insensitive search
static string toLower(const string& s) {
    string result = s;
    transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

// Keeps asking until the user enters a non-empty, non-whitespace string
static string getNonEmptyString(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        bool allSpaces = !input.empty();
        for (char c : input) {
            if (!isspace((unsigned char)c)) { allSpaces = false; break; }
            allSpaces = true;
        }
        if (!input.empty() && !allSpaces) return input;
        cout << "Input cannot be empty. Please try again.\n";
    }
}

// Keeps asking until the user enters a valid positive number
static double getPositiveDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail() || value <= 0) {
            cin.clear(); // reset error flag so cin usable again
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard bad input
            cout << "Invalid input. Please enter a positive number.\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // clear trailing newline
            return value;
        }
    }
}

// Reads and validates an integer menu-style choice (used for picking a listing index)
static int getValidIndex(const string& prompt) {
    int value;
    cout << prompt;
    cin >> value;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return -1; // signals invalid input to caller
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return value;
}

// ---------- Add / Display / Search / Sort / Stats ----------

void Marketplace::addProduce() {
    cout << "\n--- Add New Produce Listing ---\n";
    string crop = getNonEmptyString("Crop name: ");
    string farmer = getNonEmptyString("Farmer name: ");
    string location = getNonEmptyString("Location: ");
    double qty = getPositiveDouble("Quantity (kg): ");
    double price = getPositiveDouble("Price per kg (Rs): ");

    listings.push_back(Produce(crop, farmer, location, qty, price));
    cout << "Listing added successfully!\n";
}

void Marketplace::displayAll() const {
    if (listings.empty()) {
        cout << "\nNo produce listings yet.\n";
        return;
    }
    cout << "\n--- All Produce Listings (" << listings.size() << ") ---\n";
    for (const auto& item : listings) {
        item.display();
    }
}

void Marketplace::displayAllIndexed() const {
    if (listings.empty()) {
        cout << "\nNo produce listings yet.\n";
        return;
    }
    cout << "\n--- Listings ---\n";
    for (size_t i = 0; i < listings.size(); i++) {
        cout << "[" << (i + 1) << "] ";
        listings[i].display();
    }
}

void Marketplace::searchByCrop(const string& crop) const {
    bool found = false;
    string cropLower = toLower(crop);

    cout << "\n--- Search Results for crop: \"" << crop << "\" ---\n";
    for (const auto& item : listings) {
        if (toLower(item.getCrop()).find(cropLower) != string::npos) {
            item.display();
            found = true;
        }
    }
    if (!found) cout << "No listings found for that crop.\n";
}

void Marketplace::searchByLocation(const string& loc) const {
    bool found = false;
    string locLower = toLower(loc);

    cout << "\n--- Search Results for location: \"" << loc << "\" ---\n";
    for (const auto& item : listings) {
        if (toLower(item.getLocation()).find(locLower) != string::npos) {
            item.display();
            found = true;
        }
    }
    if (!found) cout << "No listings found for that location.\n";
}

void Marketplace::sortByPrice() {
    sort(listings.begin(), listings.end(),
         [](const Produce& a, const Produce& b) {
             return a.getPrice() < b.getPrice();
         });
    cout << "\nListings sorted by price (low to high).\n";
}

void Marketplace::showPriceStats(const string& crop) const {
    string cropLower = toLower(crop);
    double minPrice = -1, maxPrice = -1, sum = 0;
    int count = 0;

    for (const auto& item : listings) {
        if (toLower(item.getCrop()) == cropLower) {
            double p = item.getPrice();
            if (count == 0) { minPrice = p; maxPrice = p; }
            minPrice = min(minPrice, p);
            maxPrice = max(maxPrice, p);
            sum += p;
            count++;
        }
    }

    if (count == 0) {
        cout << "\nNo data available for crop: " << crop << "\n";
        return;
    }

    cout << "\n--- Price Stats for \"" << crop << "\" ---\n";
    cout << "Listings found : " << count << "\n";
    cout << "Min price      : Rs " << minPrice << "/kg\n";
    cout << "Max price      : Rs " << maxPrice << "/kg\n";
    cout << "Average price  : Rs " << (sum / count) << "/kg\n";
}

// ---------- Edit / Delete ----------

void Marketplace::editListing() {
    displayAllIndexed();
    if (listings.empty()) return;

    try {
        int idx = getValidIndex("\nEnter listing number to edit (0 to cancel): ");
        if (idx == -1) throw invalid_argument("That's not a valid number.");
        if (idx == 0) { cout << "Cancelled.\n"; return; }
        if (idx < 1 || idx > (int)listings.size())
            throw InvalidListingException("Listing number " + to_string(idx) + " does not exist.");

        Produce& item = listings[idx - 1];
        cout << "\nEditing:\n";
        item.display();

        string crop = getNonEmptyString("New crop name: ");
        string farmer = getNonEmptyString("New farmer name: ");
        string location = getNonEmptyString("New location: ");
        double qty = getPositiveDouble("New quantity (kg): ");
        double price = getPositiveDouble("New price per kg (Rs): ");

        item.setCrop(crop);
        item.setFarmer(farmer);
        item.setLocation(location);
        item.setQuantity(qty);
        item.setPrice(price);

        cout << "Listing updated successfully!\n";
        saveToFile();

    } catch (const InvalidListingException& e) {
        cout << "Error: " << e.what() << "\n";
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void Marketplace::deleteListing() {
    displayAllIndexed();
    if (listings.empty()) return;

    try {
        int idx = getValidIndex("\nEnter listing number to delete (0 to cancel): ");
        if (idx == -1) throw invalid_argument("That's not a valid number.");
        if (idx == 0) { cout << "Cancelled.\n"; return; }
        if (idx < 1 || idx > (int)listings.size())
            throw InvalidListingException("Listing number " + to_string(idx) + " does not exist.");

        cout << "Deleting: ";
        listings[idx - 1].display();
        listings.erase(listings.begin() + (idx - 1));
        cout << "Listing deleted.\n";
        saveToFile();

    } catch (const InvalidListingException& e) {
        cout << "Error: " << e.what() << "\n";
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << "\n";
    }
}

// ---------- Buyer / Order ----------

void Marketplace::placeOrder() {
    displayAllIndexed();
    if (listings.empty()) return;

    try {
        int idx = getValidIndex("\nEnter listing number to buy from (0 to cancel): ");
        if (idx == -1) throw invalid_argument("That's not a valid number.");
        if (idx == 0) { cout << "Cancelled.\n"; return; }
        if (idx < 1 || idx > (int)listings.size())
            throw InvalidListingException("Listing number " + to_string(idx) + " does not exist.");

        Produce& item = listings[idx - 1];
        cout << "\nBuying from: ";
        item.display();

        string buyerName = getNonEmptyString("Your name (buyer): ");
        double qtyWanted = getPositiveDouble("Quantity to buy (kg): ");

        item.reduceQuantity(qtyWanted); // throws InsufficientStockException if not enough stock

        double total = qtyWanted * item.getPrice();
        orders.push_back(Order(buyerName, item.getCrop(), item.getFarmer(), qtyWanted, total));
        cout << "Order placed! Total amount: Rs " << total << "\n";

        if (item.getQuantity() <= 0.0001) { // treat near-zero as sold out (double precision)
            cout << "Listing sold out and removed.\n";
            listings.erase(listings.begin() + (idx - 1));
        }

        saveToFile();
        saveOrders();

    } catch (const InsufficientStockException& e) {
        cout << "Order failed: " << e.what() << "\n";
    } catch (const InvalidListingException& e) {
        cout << "Error: " << e.what() << "\n";
    } catch (const invalid_argument& e) {
        cout << "Error: " << e.what() << "\n";
    }
}

void Marketplace::viewOrderHistory() const {
    if (orders.empty()) {
        cout << "\nNo orders placed yet.\n";
        return;
    }
    cout << "\n--- Order History (" << orders.size() << ") ---\n";
    for (const auto& o : orders) o.display();
}

// ---------- File persistence ----------

void Marketplace::saveToFile() const {
    ofstream out(dataFile);
    if (!out) {
        cout << "Error: could not open file for saving.\n";
        return;
    }
    for (const auto& item : listings) {
        out << item.getCrop() << "|"
            << item.getFarmer() << "|"
            << item.getLocation() << "|"
            << item.getQuantity() << "|"
            << item.getPrice() << "\n";
    }
}

void Marketplace::loadFromFile() {
    ifstream in(dataFile);
    if (!in) return; // fine on first run, file doesn't exist yet

    string line;
    int lineNum = 0;
    while (getline(in, line)) {
        lineNum++;
        if (line.empty()) continue;

        try {
            stringstream ss(line);
            string crop, farmer, location, qtyStr, priceStr;

            getline(ss, crop, '|');
            getline(ss, farmer, '|');
            getline(ss, location, '|');
            getline(ss, qtyStr, '|');
            getline(ss, priceStr, '|');

            if (crop.empty() || farmer.empty() || location.empty() || qtyStr.empty() || priceStr.empty())
                throw runtime_error("missing field(s)");

            double qty = stod(qtyStr);   // throws invalid_argument / out_of_range on bad numbers
            double price = stod(priceStr);

            listings.push_back(Produce(crop, farmer, location, qty, price));

        } catch (const exception& e) {
            // Don't let one bad line crash the whole program - skip it and warn the user
            cout << "Warning: skipping corrupted line " << lineNum
                 << " in " << dataFile << " (" << e.what() << ")\n";
        }
    }
}

void Marketplace::saveOrders() const {
    ofstream out(orderFile);
    if (!out) return;
    for (const auto& o : orders) {
        out << o.getBuyer() << "|" << o.getCrop() << "|" << o.getFarmer() << "|"
            << o.getQuantity() << "|" << o.getTotal() << "\n";
    }
}

void Marketplace::loadOrders() {
    ifstream in(orderFile);
    if (!in) return;

    string line;
    int lineNum = 0;
    while (getline(in, line)) {
        lineNum++;
        if (line.empty()) continue;

        try {
            stringstream ss(line);
            string buyer, crop, farmer, qtyStr, totalStr;

            getline(ss, buyer, '|');
            getline(ss, crop, '|');
            getline(ss, farmer, '|');
            getline(ss, qtyStr, '|');
            getline(ss, totalStr, '|');

            if (buyer.empty() || crop.empty() || farmer.empty() || qtyStr.empty() || totalStr.empty())
                throw runtime_error("missing field(s)");

            orders.push_back(Order(buyer, crop, farmer, stod(qtyStr), stod(totalStr)));

        } catch (const exception& e) {
            cout << "Warning: skipping corrupted line " << lineNum
                 << " in " << orderFile << " (" << e.what() << ")\n";
        }
    }
}
