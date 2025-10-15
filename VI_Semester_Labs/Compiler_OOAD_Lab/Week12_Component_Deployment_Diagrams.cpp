#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std;

// Component class
class Component {
private:
    string name;
    vector<string> providedInterfaces;
    vector<string> requiredInterfaces;
    
public:
    Component(string n) : name(n) {}
    
    void addProvidedInterface(string interface) {
        providedInterfaces.push_back(interface);
    }
    
    void addRequiredInterface(string interface) {
        requiredInterfaces.push_back(interface);
    }
    
    void display() {
        cout << "\n[Component: " << name << "]" << endl;
        cout << "  Provided Interfaces:" << endl;
        for (const auto& iface : providedInterfaces) {
            cout << "    ○ " << iface << endl;
        }
        cout << "  Required Interfaces:" << endl;
        for (const auto& iface : requiredInterfaces) {
            cout << "    ◐ " << iface << endl;
        }
    }
    
    string getName() { return name; }
};

// Node (Hardware/Server) class
class Node {
private:
    string name;
    string type;  // web_server, app_server, database, client
    vector<Component*> deployedComponents;
    
public:
    Node(string n, string t) : name(n), type(t) {}
    
    void deployComponent(Component* component) {
        deployedComponents.push_back(component);
    }
    
    void display() {
        cout << "\n╔═══════════════════════════════════╗" << endl;
        cout << "║ Node: " << name << endl;
        cout << "║ Type: " << type << endl;
        cout << "╠═══════════════════════════════════╣" << endl;
        cout << "║ Deployed Components:" << endl;
        for (const auto& comp : deployedComponents) {
            cout << "║   • " << comp->getName() << endl;
        }
        cout << "╚═══════════════════════════════════╝" << endl;
    }
    
    string getName() { return name; }
};

// Communication path
class CommunicationPath {
private:
    Node* source;
    Node* destination;
    string protocol;
    
public:
    CommunicationPath(Node* src, Node* dest, string proto) 
        : source(src), destination(dest), protocol(proto) {}
    
    void display() {
        cout << source->getName() << " <--" << protocol << "--> " 
             << destination->getName() << endl;
    }
};

// E-commerce system architecture
class EcommerceArchitecture {
private:
    vector<Component*> components;
    vector<Node*> nodes;
    vector<CommunicationPath*> communications;
    
public:
    void setupComponents() {
        cout << "========================================\n";
        cout << "COMPONENT DIAGRAM: E-commerce System\n";
        cout << "========================================\n";
        
        // Frontend components
        Component* uiComponent = new Component("User Interface");
        uiComponent->addProvidedInterface("IUserDisplay");
        uiComponent->addRequiredInterface("IProductCatalog");
        uiComponent->addRequiredInterface("IShoppingCart");
        components.push_back(uiComponent);
        
        // Business logic components
        Component* catalogComponent = new Component("Product Catalog");
        catalogComponent->addProvidedInterface("IProductCatalog");
        catalogComponent->addRequiredInterface("IDatabase");
        components.push_back(catalogComponent);
        
        Component* cartComponent = new Component("Shopping Cart");
        cartComponent->addProvidedInterface("IShoppingCart");
        cartComponent->addRequiredInterface("IOrderProcessing");
        components.push_back(cartComponent);
        
        Component* orderComponent = new Component("Order Processing");
        orderComponent->addProvidedInterface("IOrderProcessing");
        orderComponent->addRequiredInterface("IPaymentGateway");
        orderComponent->addRequiredInterface("IDatabase");
        components.push_back(orderComponent);
        
        // External components
        Component* paymentComponent = new Component("Payment Gateway");
        paymentComponent->addProvidedInterface("IPaymentGateway");
        components.push_back(paymentComponent);
        
        // Data access components
        Component* databaseComponent = new Component("Database Access Layer");
        databaseComponent->addProvidedInterface("IDatabase");
        components.push_back(databaseComponent);
        
        cout << "\nComponents Created:" << endl;
        for (auto comp : components) {
            comp->display();
        }
    }
    
    void setupDeployment() {
        cout << "\n\n========================================\n";
        cout << "DEPLOYMENT DIAGRAM: E-commerce System\n";
        cout << "========================================\n";
        
        // Create nodes
        Node* clientNode = new Node("Client Machine", "client");
        Node* webServerNode = new Node("Web Server", "web_server");
        Node* appServerNode = new Node("Application Server", "app_server");
        Node* dbServerNode = new Node("Database Server", "database");
        Node* paymentServerNode = new Node("Payment Gateway Server", "external");
        
        // Deploy components to nodes
        clientNode->deployComponent(components[0]);  // UI
        webServerNode->deployComponent(components[0]);  // UI (also on web server)
        appServerNode->deployComponent(components[1]);  // Catalog
        appServerNode->deployComponent(components[2]);  // Cart
        appServerNode->deployComponent(components[3]);  // Order Processing
        paymentServerNode->deployComponent(components[4]);  // Payment
        dbServerNode->deployComponent(components[5]);  // Database
        
        nodes.push_back(clientNode);
        nodes.push_back(webServerNode);
        nodes.push_back(appServerNode);
        nodes.push_back(dbServerNode);
        nodes.push_back(paymentServerNode);
        
        // Create communication paths
        communications.push_back(new CommunicationPath(
            clientNode, webServerNode, "HTTPS"));
        communications.push_back(new CommunicationPath(
            webServerNode, appServerNode, "HTTP/REST"));
        communications.push_back(new CommunicationPath(
            appServerNode, dbServerNode, "JDBC/SQL"));
        communications.push_back(new CommunicationPath(
            appServerNode, paymentServerNode, "HTTPS/API"));
        
        cout << "\nDeployment Nodes:" << endl;
        for (auto node : nodes) {
            node->display();
        }
        
        cout << "\nCommunication Paths:" << endl;
        cout << "─────────────────────────────────────" << endl;
        for (auto comm : communications) {
            comm->display();
        }
    }
    
    void displayNetworkTopology() {
        cout << "\n\n========================================\n";
        cout << "NETWORK TOPOLOGY\n";
        cout << "========================================\n\n";
        
        cout << "                  Internet" << endl;
        cout << "                     |" << endl;
        cout << "                     | HTTPS" << endl;
        cout << "                     ↓" << endl;
        cout << "          ╔═══════════════════╗" << endl;
        cout << "          ║   Web Server      ║" << endl;
        cout << "          ║   (Port: 443)     ║" << endl;
        cout << "          ╚═══════════════════╝" << endl;
        cout << "                     |" << endl;
        cout << "                     | HTTP/REST" << endl;
        cout << "                     ↓" << endl;
        cout << "          ╔═══════════════════╗" << endl;
        cout << "          ║  App Server       ║" << endl;
        cout << "          ║  (Port: 8080)     ║" << endl;
        cout << "          ╚═══════════════════╝" << endl;
        cout << "              /              \\" << endl;
        cout << "             /                \\" << endl;
        cout << "        JDBC/SQL          HTTPS/API" << endl;
        cout << "           /                    \\" << endl;
        cout << "          ↓                      ↓" << endl;
        cout << "  ╔═══════════════╗      ╔═══════════════╗" << endl;
        cout << "  ║ DB Server     ║      ║ Payment       ║" << endl;
        cout << "  ║ (Port: 3306)  ║      ║ Gateway       ║" << endl;
        cout << "  ╚═══════════════╝      ╚═══════════════╝" << endl;
        cout << endl;
    }
    
    void displayComponentDependencies() {
        cout << "\n========================================\n";
        cout << "COMPONENT DEPENDENCIES\n";
        cout << "========================================\n\n";
        
        cout << "[User Interface]" << endl;
        cout << "    ↓ requires" << endl;
        cout << "[Product Catalog] ← → [Database Access]" << endl;
        cout << "    ↓ requires         ↑" << endl;
        cout << "[Shopping Cart]        |" << endl;
        cout << "    ↓ requires         | requires" << endl;
        cout << "[Order Processing] ← ─┘" << endl;
        cout << "    ↓ requires" << endl;
        cout << "[Payment Gateway]" << endl;
        cout << endl;
    }
    
    ~EcommerceArchitecture() {
        for (auto comp : components) delete comp;
        for (auto node : nodes) delete node;
        for (auto comm : communications) delete comm;
    }
};

int main() {
    cout << "╔════════════════════════════════════════╗\n";
    cout << "║ COMPONENT & DEPLOYMENT DIAGRAMS        ║\n";
    cout << "║ E-commerce System Architecture         ║\n";
    cout << "╚════════════════════════════════════════╝\n\n";
    
    EcommerceArchitecture architecture;
    
    // Setup and display component diagram
    architecture.setupComponents();
    
    // Setup and display deployment diagram
    architecture.setupDeployment();
    
    // Display network topology
    architecture.displayNetworkTopology();
    
    // Display component dependencies
    architecture.displayComponentDependencies();
    
    cout << "========================================\n";
    cout << "Architecture Diagrams Complete\n";
    cout << "========================================\n";
    
    return 0;
}

/*
Sample Output:
╔════════════════════════════════════════╗
║ COMPONENT & DEPLOYMENT DIAGRAMS        ║
║ E-commerce System Architecture         ║
╚════════════════════════════════════════╝

========================================
COMPONENT DIAGRAM: E-commerce System
========================================

Components Created:

[Component: User Interface]
  Provided Interfaces:
    ○ IUserDisplay
  Required Interfaces:
    ◐ IProductCatalog
    ◐ IShoppingCart

[Component: Product Catalog]
  Provided Interfaces:
    ○ IProductCatalog
  Required Interfaces:
    ◐ IDatabase

[Component: Shopping Cart]
  Provided Interfaces:
    ○ IShoppingCart
  Required Interfaces:
    ◐ IOrderProcessing

[Component: Order Processing]
  Provided Interfaces:
    ○ IOrderProcessing
  Required Interfaces:
    ◐ IPaymentGateway
    ◐ IDatabase

[Component: Payment Gateway]
  Provided Interfaces:
    ○ IPaymentGateway

[Component: Database Access Layer]
  Provided Interfaces:
    ○ IDatabase


========================================
DEPLOYMENT DIAGRAM: E-commerce System
========================================

Deployment Nodes:

╔═══════════════════════════════════╗
║ Node: Client Machine
║ Type: client
╠═══════════════════════════════════╣
║ Deployed Components:
║   • User Interface
╚═══════════════════════════════════╝

╔═══════════════════════════════════╗
║ Node: Web Server
║ Type: web_server
╠═══════════════════════════════════╣
║ Deployed Components:
║   • User Interface
╚═══════════════════════════════════╝

╔═══════════════════════════════════╗
║ Node: Application Server
║ Type: app_server
╠═══════════════════════════════════╣
║ Deployed Components:
║   • Product Catalog
║   • Shopping Cart
║   • Order Processing
╚═══════════════════════════════════╝

╔═══════════════════════════════════╗
║ Node: Database Server
║ Type: database
╠═══════════════════════════════════╣
║ Deployed Components:
║   • Database Access Layer
╚═══════════════════════════════════╝

╔═══════════════════════════════════╗
║ Node: Payment Gateway Server
║ Type: external
╠═══════════════════════════════════╣
║ Deployed Components:
║   • Payment Gateway
╚═══════════════════════════════════╝

Communication Paths:
─────────────────────────────────────
Client Machine <--HTTPS--> Web Server
Web Server <--HTTP/REST--> Application Server
Application Server <--JDBC/SQL--> Database Server
Application Server <--HTTPS/API--> Payment Gateway Server


========================================
NETWORK TOPOLOGY
========================================

                  Internet
                     |
                     | HTTPS
                     ↓
          ╔═══════════════════╗
          ║   Web Server      ║
          ║   (Port: 443)     ║
          ╚═══════════════════╝
                     |
                     | HTTP/REST
                     ↓
          ╔═══════════════════╗
          ║  App Server       ║
          ║  (Port: 8080)     ║
          ╚═══════════════════╝
              /              \
             /                \
        JDBC/SQL          HTTPS/API
           /                    \
          ↓                      ↓
  ╔═══════════════╗      ╔═══════════════╗
  ║ DB Server     ║      ║ Payment       ║
  ║ (Port: 3306)  ║      ║ Gateway       ║
  ╚═══════════════╝      ╚═══════════════╝


========================================
COMPONENT DEPENDENCIES
========================================

[User Interface]
    ↓ requires
[Product Catalog] ← → [Database Access]
    ↓ requires         ↑
[Shopping Cart]        |
    ↓ requires         | requires
[Order Processing] ← ─┘
    ↓ requires
[Payment Gateway]

========================================
Architecture Diagrams Complete
========================================
*/
