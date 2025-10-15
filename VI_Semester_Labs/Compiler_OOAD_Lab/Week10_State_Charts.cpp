#include <iostream>
#include <string>
#include <vector>
using namespace std;

// State enumeration
enum OrderState {
    CREATED,
    PAYMENT_PENDING,
    PAID,
    PROCESSING,
    SHIPPED,
    OUT_FOR_DELIVERY,
    DELIVERED,
    CANCELLED,
    RETURNED
};

// Order class with state management
class Order {
private:
    string orderId;
    OrderState currentState;
    vector<string> stateHistory;
    
    string stateToString(OrderState state) {
        switch(state) {
            case CREATED: return "CREATED";
            case PAYMENT_PENDING: return "PAYMENT_PENDING";
            case PAID: return "PAID";
            case PROCESSING: return "PROCESSING";
            case SHIPPED: return "SHIPPED";
            case OUT_FOR_DELIVERY: return "OUT_FOR_DELIVERY";
            case DELIVERED: return "DELIVERED";
            case CANCELLED: return "CANCELLED";
            case RETURNED: return "RETURNED";
            default: return "UNKNOWN";
        }
    }
    
    void logStateChange(OrderState newState) {
        string transition = stateToString(currentState) + " -> " + stateToString(newState);
        stateHistory.push_back(transition);
        cout << "[State Transition] " << transition << endl;
        currentState = newState;
    }
    
public:
    Order(string id) : orderId(id), currentState(CREATED) {
        cout << "\n[Order " << orderId << " Created]" << endl;
        cout << "[Initial State] " << stateToString(currentState) << endl;
        stateHistory.push_back("Initial: " + stateToString(currentState));
    }
    
    // Transition: Created -> Payment Pending
    bool initiatePayment() {
        if (currentState == CREATED) {
            cout << "\n[Event] Initiate Payment" << endl;
            logStateChange(PAYMENT_PENDING);
            return true;
        }
        cout << "[Error] Cannot initiate payment from " << stateToString(currentState) << endl;
        return false;
    }
    
    // Transition: Payment Pending -> Paid
    bool confirmPayment() {
        if (currentState == PAYMENT_PENDING) {
            cout << "\n[Event] Payment Confirmed" << endl;
            logStateChange(PAID);
            return true;
        }
        cout << "[Error] Cannot confirm payment from " << stateToString(currentState) << endl;
        return false;
    }
    
    // Transition: Paid -> Processing
    bool startProcessing() {
        if (currentState == PAID) {
            cout << "\n[Event] Start Processing Order" << endl;
            logStateChange(PROCESSING);
            return true;
        }
        cout << "[Error] Cannot start processing from " << stateToString(currentState) << endl;
        return false;
    }
    
    // Transition: Processing -> Shipped
    bool shipOrder() {
        if (currentState == PROCESSING) {
            cout << "\n[Event] Order Shipped" << endl;
            logStateChange(SHIPPED);
            return true;
        }
        cout << "[Error] Cannot ship from " << stateToString(currentState) << endl;
        return false;
    }
    
    // Transition: Shipped -> Out for Delivery
    bool outForDelivery() {
        if (currentState == SHIPPED) {
            cout << "\n[Event] Out for Delivery" << endl;
            logStateChange(OUT_FOR_DELIVERY);
            return true;
        }
        cout << "[Error] Cannot change to out for delivery from " << stateToString(currentState) << endl;
        return false;
    }
    
    // Transition: Out for Delivery -> Delivered
    bool deliverOrder() {
        if (currentState == OUT_FOR_DELIVERY) {
            cout << "\n[Event] Order Delivered" << endl;
            logStateChange(DELIVERED);
            return true;
        }
        cout << "[Error] Cannot deliver from " << stateToString(currentState) << endl;
        return false;
    }
    
    // Transition: Any state -> Cancelled (except Delivered)
    bool cancelOrder() {
        if (currentState != DELIVERED && currentState != CANCELLED) {
            cout << "\n[Event] Order Cancelled" << endl;
            logStateChange(CANCELLED);
            return true;
        }
        cout << "[Error] Cannot cancel order in " << stateToString(currentState) << " state" << endl;
        return false;
    }
    
    // Transition: Delivered -> Returned
    bool returnOrder() {
        if (currentState == DELIVERED) {
            cout << "\n[Event] Order Returned" << endl;
            logStateChange(RETURNED);
            return true;
        }
        cout << "[Error] Cannot return order from " << stateToString(currentState) << endl;
        return false;
    }
    
    OrderState getCurrentState() {
        return currentState;
    }
    
    void displayStateHistory() {
        cout << "\n[State History for Order " << orderId << "]" << endl;
        cout << string(50, '-') << endl;
        for (size_t i = 0; i < stateHistory.size(); i++) {
            cout << i + 1 << ". " << stateHistory[i] << endl;
        }
        cout << string(50, '-') << endl;
        cout << "Current State: " << stateToString(currentState) << endl;
    }
};

void displayStateChartDiagram() {
    cout << "\n========================================\n";
    cout << "STATE CHART DIAGRAM: Order Processing\n";
    cout << "========================================\n\n";
    
    cout << "States:\n";
    cout << "  [CREATED] -> Initial state\n";
    cout << "  [PAYMENT_PENDING] -> Awaiting payment\n";
    cout << "  [PAID] -> Payment completed\n";
    cout << "  [PROCESSING] -> Order being processed\n";
    cout << "  [SHIPPED] -> Order shipped\n";
    cout << "  [OUT_FOR_DELIVERY] -> Out for delivery\n";
    cout << "  [DELIVERED] -> Final state (success)\n";
    cout << "  [CANCELLED] -> Final state (cancelled)\n";
    cout << "  [RETURNED] -> Final state (returned)\n\n";
    
    cout << "Transitions:\n";
    cout << "  CREATED --> PAYMENT_PENDING [initiatePayment]\n";
    cout << "  PAYMENT_PENDING --> PAID [confirmPayment]\n";
    cout << "  PAID --> PROCESSING [startProcessing]\n";
    cout << "  PROCESSING --> SHIPPED [shipOrder]\n";
    cout << "  SHIPPED --> OUT_FOR_DELIVERY [outForDelivery]\n";
    cout << "  OUT_FOR_DELIVERY --> DELIVERED [deliverOrder]\n";
    cout << "  DELIVERED --> RETURNED [returnOrder]\n";
    cout << "  Any State --> CANCELLED [cancelOrder] (except DELIVERED)\n\n";
}

int main() {
    cout << "========================================\n";
    cout << "STATE CHART DIAGRAM IMPLEMENTATION\n";
    cout << "========================================\n";
    
    displayStateChartDiagram();
    
    // Scenario 1: Successful order delivery
    cout << "\n*** SCENARIO 1: Successful Order Delivery ***\n";
    cout << string(50, '=') << endl;
    
    Order order1("ORD001");
    order1.initiatePayment();
    order1.confirmPayment();
    order1.startProcessing();
    order1.shipOrder();
    order1.outForDelivery();
    order1.deliverOrder();
    order1.displayStateHistory();
    
    // Scenario 2: Order cancellation
    cout << "\n\n*** SCENARIO 2: Order Cancellation ***\n";
    cout << string(50, '=') << endl;
    
    Order order2("ORD002");
    order2.initiatePayment();
    order2.confirmPayment();
    order2.cancelOrder();  // Cancel during processing
    order2.displayStateHistory();
    
    // Scenario 3: Order return after delivery
    cout << "\n\n*** SCENARIO 3: Order Return ***\n";
    cout << string(50, '=') << endl;
    
    Order order3("ORD003");
    order3.initiatePayment();
    order3.confirmPayment();
    order3.startProcessing();
    order3.shipOrder();
    order3.outForDelivery();
    order3.deliverOrder();
    order3.returnOrder();  // Return after delivery
    order3.displayStateHistory();
    
    // Scenario 4: Invalid transition attempt
    cout << "\n\n*** SCENARIO 4: Invalid Transition ***\n";
    cout << string(50, '=') << endl;
    
    Order order4("ORD004");
    order4.initiatePayment();
    order4.shipOrder();  // Invalid: cannot ship from PAYMENT_PENDING
    order4.displayStateHistory();
    
    cout << "\n========================================\n";
    cout << "State Chart Implementation Complete\n";
    cout << "========================================\n";
    
    return 0;
}

/*
Sample Output:
========================================
STATE CHART DIAGRAM IMPLEMENTATION
========================================

========================================
STATE CHART DIAGRAM: Order Processing
========================================

States:
  [CREATED] -> Initial state
  [PAYMENT_PENDING] -> Awaiting payment
  [PAID] -> Payment completed
  [PROCESSING] -> Order being processed
  [SHIPPED] -> Order shipped
  [OUT_FOR_DELIVERY] -> Out for delivery
  [DELIVERED] -> Final state (success)
  [CANCELLED] -> Final state (cancelled)
  [RETURNED] -> Final state (returned)

Transitions:
  CREATED --> PAYMENT_PENDING [initiatePayment]
  PAYMENT_PENDING --> PAID [confirmPayment]
  PAID --> PROCESSING [startProcessing]
  PROCESSING --> SHIPPED [shipOrder]
  SHIPPED --> OUT_FOR_DELIVERY [outForDelivery]
  OUT_FOR_DELIVERY --> DELIVERED [deliverOrder]
  DELIVERED --> RETURNED [returnOrder]
  Any State --> CANCELLED [cancelOrder] (except DELIVERED)


*** SCENARIO 1: Successful Order Delivery ***
==================================================

[Order ORD001 Created]
[Initial State] CREATED

[Event] Initiate Payment
[State Transition] CREATED -> PAYMENT_PENDING

[Event] Payment Confirmed
[State Transition] PAYMENT_PENDING -> PAID

[Event] Start Processing Order
[State Transition] PAID -> PROCESSING

[Event] Order Shipped
[State Transition] PROCESSING -> SHIPPED

[Event] Out for Delivery
[State Transition] SHIPPED -> OUT_FOR_DELIVERY

[Event] Order Delivered
[State Transition] OUT_FOR_DELIVERY -> DELIVERED

[State History for Order ORD001]
--------------------------------------------------
1. Initial: CREATED
2. CREATED -> PAYMENT_PENDING
3. PAYMENT_PENDING -> PAID
4. PAID -> PROCESSING
5. PROCESSING -> SHIPPED
6. SHIPPED -> OUT_FOR_DELIVERY
7. OUT_FOR_DELIVERY -> DELIVERED
--------------------------------------------------
Current State: DELIVERED
*/
