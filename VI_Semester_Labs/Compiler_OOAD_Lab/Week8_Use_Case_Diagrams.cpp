#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Actor: Customer
class Customer {
private:
    string name;
    string customerId;
    
public:
    Customer(string n, string id) : name(n), customerId(id) {}
    
    void browseProducts() {
        cout << "[Use Case] " << name << " is browsing products\n";
    }
    
    void searchProduct(string productName) {
        cout << "[Use Case] " << name << " is searching for: " << productName << "\n";
    }
    
    void addToCart(string product) {
        cout << "[Use Case] " << name << " added " << product << " to cart\n";
    }
    
    void checkout() {
        cout << "[Use Case] " << name << " is checking out\n";
    }
    
    void makePayment(string method) {
        cout << "[Use Case] " << name << " is making payment via " << method << "\n";
    }
    
    void trackOrder(string orderId) {
        cout << "[Use Case] " << name << " is tracking order: " << orderId << "\n";
    }
    
    string getName() { return name; }
};

// Actor: Admin
class Admin {
private:
    string adminId;
    string name;
    
public:
    Admin(string id, string n) : adminId(id), name(n) {}
    
    void manageProducts() {
        cout << "[Use Case] Admin " << name << " is managing products\n";
    }
    
    void addProduct(string productName) {
        cout << "[Use Case] Admin " << name << " added product: " << productName << "\n";
    }
    
    void removeProduct(string productName) {
        cout << "[Use Case] Admin " << name << " removed product: " << productName << "\n";
    }
    
    void viewOrders() {
        cout << "[Use Case] Admin " << name << " is viewing all orders\n";
    }
    
    void manageInventory() {
        cout << "[Use Case] Admin " << name << " is managing inventory\n";
    }
    
    void generateReports() {
        cout << "[Use Case] Admin " << name << " is generating sales reports\n";
    }
};

// System: Online Shopping System
class OnlineShoppingSystem {
private:
    string systemName;
    
public:
    OnlineShoppingSystem(string name) : systemName(name) {
        cout << "\n========================================\n";
        cout << "System: " << systemName << "\n";
        cout << "========================================\n\n";
    }
    
    void displayUseCaseDiagram() {
        cout << "USE CASE DIAGRAM - Online Shopping System\n\n";
        cout << "Actors:\n";
        cout << "  1. Customer\n";
        cout << "  2. Admin\n";
        cout << "  3. Payment Gateway (External System)\n\n";
        
        cout << "Use Cases for Customer:\n";
        cout << "  - Browse Products\n";
        cout << "  - Search Product\n";
        cout << "  - Add to Cart\n";
        cout << "  - Checkout\n";
        cout << "  - Make Payment\n";
        cout << "  - Track Order\n\n";
        
        cout << "Use Cases for Admin:\n";
        cout << "  - Manage Products\n";
        cout << "  - Add Product\n";
        cout << "  - Remove Product\n";
        cout << "  - View Orders\n";
        cout << "  - Manage Inventory\n";
        cout << "  - Generate Reports\n\n";
        
        cout << "Relationships:\n";
        cout << "  - Customer <<includes>> Login\n";
        cout << "  - Checkout <<includes>> Calculate Total\n";
        cout << "  - Make Payment <<extends>> Payment Gateway\n\n";
    }
    
    void processPayment(Customer& customer, string method) {
        cout << "[System] Processing payment for " << customer.getName() << "\n";
        customer.makePayment(method);
        cout << "[System] Payment successful!\n";
    }
};

int main() {
    // Create system
    OnlineShoppingSystem system("ShopEasy - Online Shopping Platform");
    
    // Display use case diagram
    system.displayUseCaseDiagram();
    
    cout << "========================================\n";
    cout << "USE CASE EXECUTION SCENARIO\n";
    cout << "========================================\n\n";
    
    // Create actors
    Customer customer1("John Doe", "CUST001");
    Admin admin1("ADM001", "Alice Admin");
    
    cout << "--- Customer Use Cases ---\n";
    customer1.browseProducts();
    customer1.searchProduct("Laptop");
    customer1.addToCart("Dell Laptop");
    customer1.addToCart("Wireless Mouse");
    customer1.checkout();
    system.processPayment(customer1, "Credit Card");
    customer1.trackOrder("ORD12345");
    
    cout << "\n--- Admin Use Cases ---\n";
    admin1.manageProducts();
    admin1.addProduct("Samsung Galaxy S21");
    admin1.viewOrders();
    admin1.manageInventory();
    admin1.generateReports();
    admin1.removeProduct("Old Product XYZ");
    
    cout << "\n========================================\n";
    cout << "Use Case Diagram Implementation Complete\n";
    cout << "========================================\n";
    
    return 0;
}

/*
Sample Output:
========================================
System: ShopEasy - Online Shopping Platform
========================================

USE CASE DIAGRAM - Online Shopping System

Actors:
  1. Customer
  2. Admin
  3. Payment Gateway (External System)

Use Cases for Customer:
  - Browse Products
  - Search Product
  - Add to Cart
  - Checkout
  - Make Payment
  - Track Order

Use Cases for Admin:
  - Manage Products
  - Add Product
  - Remove Product
  - View Orders
  - Manage Inventory
  - Generate Reports

Relationships:
  - Customer <<includes>> Login
  - Checkout <<includes>> Calculate Total
  - Make Payment <<extends>> Payment Gateway

========================================
USE CASE EXECUTION SCENARIO
========================================

--- Customer Use Cases ---
[Use Case] John Doe is browsing products
[Use Case] John Doe is searching for: Laptop
[Use Case] John Doe added Dell Laptop to cart
[Use Case] John Doe added Wireless Mouse to cart
[Use Case] John Doe is checking out
[System] Processing payment for John Doe
[Use Case] John Doe is making payment via Credit Card
[System] Payment successful!
[Use Case] John Doe is tracking order: ORD12345

--- Admin Use Cases ---
[Use Case] Admin Alice Admin is managing products
[Use Case] Admin Alice Admin added product: Samsung Galaxy S21
[Use Case] Admin Alice Admin is viewing all orders
[Use Case] Admin Alice Admin is managing inventory
[Use Case] Admin Alice Admin is generating sales reports
[Use Case] Admin Alice Admin removed product: Old Product XYZ

========================================
Use Case Diagram Implementation Complete
========================================
*/
