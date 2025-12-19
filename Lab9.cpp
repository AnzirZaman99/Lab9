#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

class StreetVendor {
private:
    string vendorName;
    string location;
    string itemName;
    int inventory;          // how many items left
    double price;           // price per item
    double revenue;         // total money made

public:
    // Default constructor
    StreetVendor() {
        vendorName = "Unknown Vendor";
        location = "NYC";
        itemName = "Hot Dog";
        inventory = 0;
        price = 0.0;
        revenue = 0.0;
    }

    // Parameterized constructor
    StreetVendor(string vName, string loc, string item, int inv, double pr) {
        vendorName = vName;
        location = loc;
        itemName = item;
        inventory = (inv >= 0) ? inv : 0;
        price = (pr >= 0) ? pr : 0.0;
        revenue = 0.0;
    }

    // Getters (read-only access to private variables)
    string getVendorName() const { return vendorName; }
    string getLocation() const { return location; }
    string getItemName() const { return itemName; }
    int getInventory() const { return inventory; }
    double getPrice() const { return price; }
    double getRevenue() const { return revenue; }

    // Setters (controlled updates)
    void setLocation(string loc) {
        if (!loc.empty()) location = loc;
    }

    void setPrice(double pr) {
        if (pr >= 0) price = pr;
    }

    void restock(int amount) {
        if (amount > 0) inventory += amount;
    }

    // Method: sell items
    void sell(int quantity) {
        if (quantity <= 0) {
            cout << "❌ Invalid quantity. Try again.\n";
            return;
        }

        if (inventory == 0) {
            cout << "🚫 SOLD OUT! No " << itemName << " left.\n";
            return;
        }

        if (quantity > inventory) {
            cout << "⚠️ Only " << inventory << " left. Selling all remaining.\n";
            quantity = inventory;
        }

        inventory -= quantity;
        double sale = quantity * price;
        revenue += sale;

        cout << "✅ Sold " << quantity << " " << itemName
             << "(s) for $" << fixed << setprecision(2) << sale << "\n";
    }

    // Method: display vendor info
    void display() const {
        cout << "\n🗽 NYC Street Vendor Summary\n";
        cout << "Vendor: " << vendorName << "\n";
        cout << "Location: " << location << "\n";
        cout << "Item: " << itemName << "\n";
        cout << "Price: $" << fixed << setprecision(2) << price << "\n";
        cout << "Inventory left: " << inventory << "\n";
        cout << "Total revenue: $" << fixed << setprecision(2) << revenue << "\n";
    }
};

int main() {
    // Create objects (vendors)
    StreetVendor cart1("Tony", "Times Square", "Hot Dog", 20, 3.50);
    StreetVendor cart2("Maya", "Harlem", "Chopped Cheese", 15, 6.00);

    // Display starting info
    cart1.display();
    cart2.display();

    // Simulate sales
    cout << "\n--- Sales Simulation ---\n";
    cart1.sell(5);
    cart1.sell(30);   // tries to sell more than inventory
    cart2.sell(3);

    // Restock and adjust price
    cart1.restock(10);
    cart2.setPrice(6.50);

    // Final display
    cart1.display();
    cart2.display();

    return 0;
}
