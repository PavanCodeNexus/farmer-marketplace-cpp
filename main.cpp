#include <iostream>
#include <limits>
#include "Marketplace.h"
using namespace std;

void printMenu() {
    cout << "\n=========================================\n";
    cout << "   FARMER MARKETPLACE & PRICE TRACKER\n";
    cout << "=========================================\n";
    cout << " 1.  Add new produce listing\n";
    cout << " 2.  View all listings\n";
    cout << " 3.  Search by crop\n";
    cout << " 4.  Search by location\n";
    cout << " 5.  Sort listings by price\n";
    cout << " 6.  View price statistics for a crop\n";
    cout << " 7.  Edit a listing\n";
    cout << " 8.  Delete a listing\n";
    cout << " 9.  Place an order (buy produce)\n";
    cout << "10.  View order history\n";
    cout << "11.  Save data now\n";
    cout << " 0.  Exit\n";
    cout << "-----------------------------------------\n";
    cout << "Enter your choice: ";
}

int main() {
    Marketplace market;
    market.loadFromFile();  // load previously saved listings, if any
    market.loadOrders();    // load previously saved orders, if any

    int choice;
    do {
        printMenu();
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        try {
        switch (choice) {
            case 1:
                market.addProduce();
                market.saveToFile(); // auto-save after every add
                break;
            case 2:
                market.displayAll();
                break;
            case 3: {
                string crop;
                cout << "Enter crop name to search: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, crop);
                market.searchByCrop(crop);
                break;
            }
            case 4: {
                string loc;
                cout << "Enter location to search: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, loc);
                market.searchByLocation(loc);
                break;
            }
            case 5:
                market.sortByPrice();
                market.displayAll();
                break;
            case 6: {
                string crop;
                cout << "Enter crop name for price stats: ";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                getline(cin, crop);
                market.showPriceStats(crop);
                break;
            }
            case 7:
                market.editListing();
                break;
            case 8:
                market.deleteListing();
                break;
            case 9:
                market.placeOrder();
                break;
            case 10:
                market.viewOrderHistory();
                break;
            case 11:
                market.saveToFile();
                market.saveOrders();
                cout << "Data saved.\n";
                break;
            case 0:
                cout << "\nSaving data and exiting. Goodbye!\n";
                market.saveToFile();
                market.saveOrders();
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
        } catch (const exception& e) {
            // Safety net: catches any exception we didn't already handle inside Marketplace
            cout << "Unexpected error: " << e.what() << "\n";
        } catch (...) {
            cout << "An unknown error occurred. Continuing...\n";
        }
    } while (choice != 0);

    return 0;
}
