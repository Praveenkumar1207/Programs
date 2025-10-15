#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Activity node class
class ActivityNode {
public:
    string name;
    string type;  // start, activity, decision, merge, fork, join, end
    
    ActivityNode(string n, string t) : name(n), type(t) {}
    
    void execute() {
        if (type == "start") {
            cout << "● [START] " << name << endl;
        } else if (type == "end") {
            cout << "◉ [END] " << name << endl;
        } else if (type == "activity") {
            cout << "  [ACTIVITY] " << name << endl;
        } else if (type == "decision") {
            cout << "  ◇ [DECISION] " << name << endl;
        } else if (type == "fork") {
            cout << "  ═══ [FORK] " << name << endl;
        } else if (type == "join") {
            cout << "  ═══ [JOIN] " << name << endl;
        }
    }
};

// Shopping workflow
class OnlineShoppingWorkflow {
private:
    vector<ActivityNode> activities;
    bool loggedIn;
    bool paymentSuccess;
    int itemCount;
    
public:
    OnlineShoppingWorkflow() : loggedIn(false), paymentSuccess(false), itemCount(0) {}
    
    void displayActivityDiagram() {
        cout << "\n========================================\n";
        cout << "ACTIVITY DIAGRAM: Online Shopping\n";
        cout << "========================================\n\n";
        
        cout << "Swimlanes:\n";
        cout << "  - Customer\n";
        cout << "  - System\n";
        cout << "  - Payment Gateway\n";
        cout << "  - Warehouse\n\n";
        
        cout << "Activities Flow:\n";
        cout << "  START\n";
        cout << "    ↓\n";
        cout << "  Browse Products\n";
        cout << "    ↓\n";
        cout << "  [Decision] User Logged In?\n";
        cout << "    ↓ [No]\n";
        cout << "  Login/Register\n";
        cout << "    ↓ [Yes]\n";
        cout << "  Add Items to Cart\n";
        cout << "    ↓\n";
        cout << "  Review Cart\n";
        cout << "    ↓\n";
        cout << "  [Decision] Proceed to Checkout?\n";
        cout << "    ↓ [Yes]\n";
        cout << "  Enter Shipping Details\n";
        cout << "    ↓\n";
        cout << "  Select Payment Method\n";
        cout << "    ↓\n";
        cout << "  [FORK - Parallel Activities]\n";
        cout << "    ├─→ Process Payment\n";
        cout << "    └─→ Reserve Items\n";
        cout << "  [JOIN]\n";
        cout << "    ↓\n";
        cout << "  [Decision] Payment Successful?\n";
        cout << "    ↓ [Yes]\n";
        cout << "  Generate Order\n";
        cout << "    ↓\n";
        cout << "  Send Confirmation Email\n";
        cout << "    ↓\n";
        cout << "  Package Order\n";
        cout << "    ↓\n";
        cout << "  Ship Order\n";
        cout << "    ↓\n";
        cout << "  END\n\n";
    }
    
    void executeWorkflow() {
        cout << "\n========================================\n";
        cout << "EXECUTING WORKFLOW\n";
        cout << "========================================\n\n";
        
        // Start
        ActivityNode start("Start Shopping", "start");
        start.execute();
        cout << "    ↓\n";
        
        // Browse products
        ActivityNode browse("Browse Products", "activity");
        browse.execute();
        cout << "    ↓\n";
        
        // Decision: Login check
        ActivityNode loginDecision("Is User Logged In?", "decision");
        loginDecision.execute();
        
        if (!loggedIn) {
            cout << "    ↓ [NO - User not logged in]\n";
            ActivityNode login("Login/Register User", "activity");
            login.execute();
            loggedIn = true;
        } else {
            cout << "    ↓ [YES - User already logged in]\n";
        }
        cout << "    ↓\n";
        
        // Add items to cart
        ActivityNode addCart("Add Items to Cart", "activity");
        addCart.execute();
        itemCount = 3;
        cout << "    → " << itemCount << " items added\n";
        cout << "    ↓\n";
        
        // Review cart
        ActivityNode reviewCart("Review Shopping Cart", "activity");
        reviewCart.execute();
        cout << "    ↓\n";
        
        // Decision: Proceed to checkout
        ActivityNode checkoutDecision("Proceed to Checkout?", "decision");
        checkoutDecision.execute();
        cout << "    ↓ [YES]\n";
        
        // Enter shipping details
        ActivityNode shipping("Enter Shipping Details", "activity");
        shipping.execute();
        cout << "    ↓\n";
        
        // Select payment method
        ActivityNode paymentMethod("Select Payment Method", "activity");
        paymentMethod.execute();
        cout << "    ↓\n";
        
        // Fork: Parallel activities
        ActivityNode fork("Parallel Processing", "fork");
        fork.execute();
        
        // Parallel activity 1
        cout << "    ├─→ ";
        ActivityNode processPayment("Process Payment via Gateway", "activity");
        processPayment.execute();
        paymentSuccess = true;
        
        // Parallel activity 2
        cout << "    └─→ ";
        ActivityNode reserveItems("Reserve Items in Warehouse", "activity");
        reserveItems.execute();
        
        // Join
        ActivityNode join("Synchronize", "join");
        join.execute();
        cout << "    ↓\n";
        
        // Decision: Payment successful
        ActivityNode paymentDecision("Payment Successful?", "decision");
        paymentDecision.execute();
        
        if (paymentSuccess) {
            cout << "    ↓ [YES - Payment successful]\n";
            
            // Generate order
            ActivityNode generateOrder("Generate Order Confirmation", "activity");
            generateOrder.execute();
            cout << "    → Order ID: ORD" << rand() % 10000 << endl;
            cout << "    ↓\n";
            
            // Send confirmation
            ActivityNode sendEmail("Send Confirmation Email", "activity");
            sendEmail.execute();
            cout << "    ↓\n";
            
            // Package order
            ActivityNode packageOrder("Package Order for Shipping", "activity");
            packageOrder.execute();
            cout << "    ↓\n";
            
            // Ship order
            ActivityNode shipOrder("Ship Order to Customer", "activity");
            shipOrder.execute();
            cout << "    ↓\n";
        } else {
            cout << "    ↓ [NO - Payment failed]\n";
            ActivityNode cancelOrder("Cancel Order & Restore Items", "activity");
            cancelOrder.execute();
            cout << "    ↓\n";
        }
        
        // End
        ActivityNode end("Order Process Complete", "end");
        end.execute();
    }
    
    void executeFailureScenario() {
        cout << "\n========================================\n";
        cout << "EXECUTING FAILURE SCENARIO\n";
        cout << "========================================\n\n";
        
        ActivityNode start("Start Shopping", "start");
        start.execute();
        cout << "    ↓\n";
        
        ActivityNode browse("Browse Products", "activity");
        browse.execute();
        cout << "    ↓\n";
        
        ActivityNode addCart("Add Items to Cart", "activity");
        addCart.execute();
        cout << "    ↓\n";
        
        ActivityNode checkoutDecision("Proceed to Checkout?", "decision");
        checkoutDecision.execute();
        cout << "    ↓ [NO - Continue Shopping]\n";
        
        ActivityNode continueShopping("Return to Product Catalog", "activity");
        continueShopping.execute();
        cout << "    ↓\n";
        
        ActivityNode end("Exit Without Purchase", "end");
        end.execute();
    }
};

int main() {
    cout << "========================================\n";
    cout << "ACTIVITY DIAGRAM IMPLEMENTATION\n";
    cout << "========================================\n";
    
    OnlineShoppingWorkflow workflow;
    
    // Display diagram
    workflow.displayActivityDiagram();
    
    // Execute successful scenario
    cout << "\n=== SCENARIO 1: Successful Purchase ===\n";
    workflow.executeWorkflow();
    
    // Execute failure scenario
    cout << "\n\n=== SCENARIO 2: Abandoned Cart ===\n";
    workflow.executeFailureScenario();
    
    cout << "\n========================================\n";
    cout << "Activity Diagram Implementation Complete\n";
    cout << "========================================\n";
    
    return 0;
}

/*
Sample Output:
========================================
ACTIVITY DIAGRAM IMPLEMENTATION
========================================

========================================
ACTIVITY DIAGRAM: Online Shopping
========================================

Swimlanes:
  - Customer
  - System
  - Payment Gateway
  - Warehouse

Activities Flow:
  START
    ↓
  Browse Products
    ↓
  [Decision] User Logged In?
    ↓ [No]
  Login/Register
    ↓ [Yes]
  Add Items to Cart
    ↓
  Review Cart
    ↓
  [Decision] Proceed to Checkout?
    ↓ [Yes]
  Enter Shipping Details
    ↓
  Select Payment Method
    ↓
  [FORK - Parallel Activities]
    ├─→ Process Payment
    └─→ Reserve Items
  [JOIN]
    ↓
  [Decision] Payment Successful?
    ↓ [Yes]
  Generate Order
    ↓
  Send Confirmation Email
    ↓
  Package Order
    ↓
  Ship Order
    ↓
  END


=== SCENARIO 1: Successful Purchase ===

========================================
EXECUTING WORKFLOW
========================================

● [START] Start Shopping
    ↓
  [ACTIVITY] Browse Products
    ↓
  ◇ [DECISION] Is User Logged In?
    ↓ [NO - User not logged in]
  [ACTIVITY] Login/Register User
    ↓
  [ACTIVITY] Add Items to Cart
    → 3 items added
    ↓
  [ACTIVITY] Review Shopping Cart
    ↓
  ◇ [DECISION] Proceed to Checkout?
    ↓ [YES]
  [ACTIVITY] Enter Shipping Details
    ↓
  [ACTIVITY] Select Payment Method
    ↓
  ═══ [FORK] Parallel Processing
    ├─→   [ACTIVITY] Process Payment via Gateway
    └─→   [ACTIVITY] Reserve Items in Warehouse
  ═══ [JOIN] Synchronize
    ↓
  ◇ [DECISION] Payment Successful?
    ↓ [YES - Payment successful]
  [ACTIVITY] Generate Order Confirmation
    → Order ID: ORD3847
    ↓
  [ACTIVITY] Send Confirmation Email
    ↓
  [ACTIVITY] Package Order for Shipping
    ↓
  [ACTIVITY] Ship Order to Customer
    ↓
◉ [END] Order Process Complete
*/
