#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

class Book {
private:
    int bookId;
    string title;
    string author;
    bool isIssued;
    
public:
    Book(int id, string t, string a) 
        : bookId(id), title(t), author(a), isIssued(false) {}
    
    int getId() { return bookId; }
    string getTitle() { return title; }
    string getAuthor() { return author; }
    bool getIssuedStatus() { return isIssued; }
    
    void issueBook() { isIssued = true; }
    void returnBook() { isIssued = false; }
    
    void display() {
        cout << "ID: " << bookId << ", Title: " << title 
             << ", Author: " << author 
             << ", Status: " << (isIssued ? "Issued" : "Available") << endl;
    }
};

class Member {
private:
    int memberId;
    string name;
    vector<int> issuedBooks;
    
public:
    Member(int id, string n) : memberId(id), name(n) {}
    
    int getId() { return memberId; }
    string getName() { return name; }
    vector<int>& getIssuedBooks() { return issuedBooks; }
    
    void issueBook(int bookId) {
        issuedBooks.push_back(bookId);
    }
    
    void returnBook(int bookId) {
        issuedBooks.erase(
            remove(issuedBooks.begin(), issuedBooks.end(), bookId),
            issuedBooks.end()
        );
    }
    
    void display() {
        cout << "Member ID: " << memberId << ", Name: " << name << endl;
        if (issuedBooks.empty()) {
            cout << "  No books issued\n";
        } else {
            cout << "  Issued Books: ";
            for (int id : issuedBooks) {
                cout << id << " ";
            }
            cout << endl;
        }
    }
};

class Library {
private:
    vector<Book> books;
    vector<Member> members;
    
public:
    void addBook(int id, string title, string author) {
        books.push_back(Book(id, title, author));
        cout << "Book added successfully!\n";
    }
    
    void addMember(int id, string name) {
        members.push_back(Member(id, name));
        cout << "Member added successfully!\n";
    }
    
    void displayBooks() {
        cout << "\n===== All Books =====\n";
        if (books.empty()) {
            cout << "No books available.\n";
            return;
        }
        for (auto& book : books) {
            book.display();
        }
    }
    
    void displayMembers() {
        cout << "\n===== All Members =====\n";
        if (members.empty()) {
            cout << "No members registered.\n";
            return;
        }
        for (auto& member : members) {
            member.display();
        }
    }
    
    void issueBook(int bookId, int memberId) {
        // Find book
        auto bookIt = find_if(books.begin(), books.end(),
            [bookId](Book& b) { return b.getId() == bookId; });
        
        if (bookIt == books.end()) {
            cout << "Book not found!\n";
            return;
        }
        
        if (bookIt->getIssuedStatus()) {
            cout << "Book already issued!\n";
            return;
        }
        
        // Find member
        auto memberIt = find_if(members.begin(), members.end(),
            [memberId](Member& m) { return m.getId() == memberId; });
        
        if (memberIt == members.end()) {
            cout << "Member not found!\n";
            return;
        }
        
        bookIt->issueBook();
        memberIt->issueBook(bookId);
        cout << "Book issued successfully!\n";
    }
    
    void returnBook(int bookId, int memberId) {
        // Find book
        auto bookIt = find_if(books.begin(), books.end(),
            [bookId](Book& b) { return b.getId() == bookId; });
        
        if (bookIt == books.end()) {
            cout << "Book not found!\n";
            return;
        }
        
        // Find member
        auto memberIt = find_if(members.begin(), members.end(),
            [memberId](Member& m) { return m.getId() == memberId; });
        
        if (memberIt == members.end()) {
            cout << "Member not found!\n";
            return;
        }
        
        bookIt->returnBook();
        memberIt->returnBook(bookId);
        cout << "Book returned successfully!\n";
    }
};

int main() {
    Library library;
    int choice, id, memberId;
    string title, author, name;
    
    // Add sample data
    library.addBook(101, "C++ Programming", "Bjarne Stroustrup");
    library.addBook(102, "Data Structures", "Mark Allen Weiss");
    library.addBook(103, "Algorithms", "Thomas Cormen");
    
    library.addMember(1, "Alice Johnson");
    library.addMember(2, "Bob Smith");
    
    while (true) {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Display All Books\n";
        cout << "2. Display All Members\n";
        cout << "3. Issue Book\n";
        cout << "4. Return Book\n";
        cout << "5. Add Book\n";
        cout << "6. Add Member\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1:
                library.displayBooks();
                break;
            case 2:
                library.displayMembers();
                break;
            case 3:
                cout << "Enter Book ID: ";
                cin >> id;
                cout << "Enter Member ID: ";
                cin >> memberId;
                library.issueBook(id, memberId);
                break;
            case 4:
                cout << "Enter Book ID: ";
                cin >> id;
                cout << "Enter Member ID: ";
                cin >> memberId;
                library.returnBook(id, memberId);
                break;
            case 5:
                cout << "Enter Book ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Title: ";
                getline(cin, title);
                cout << "Enter Author: ";
                getline(cin, author);
                library.addBook(id, title, author);
                break;
            case 6:
                cout << "Enter Member ID: ";
                cin >> id;
                cin.ignore();
                cout << "Enter Name: ";
                getline(cin, name);
                library.addMember(id, name);
                break;
            case 7:
                cout << "Thank you for using Library Management System!\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }
    
    return 0;
}

/*
Sample Output:
Book added successfully!
Book added successfully!
Book added successfully!
Member added successfully!
Member added successfully!

===== Library Management System =====
1. Display All Books
2. Display All Members
3. Issue Book
4. Return Book
5. Add Book
6. Add Member
7. Exit
Enter choice: 1

===== All Books =====
ID: 101, Title: C++ Programming, Author: Bjarne Stroustrup, Status: Available
ID: 102, Title: Data Structures, Author: Mark Allen Weiss, Status: Available
ID: 103, Title: Algorithms, Author: Thomas Cormen, Status: Available

===== Library Management System =====
1. Display All Books
2. Display All Members
3. Issue Book
4. Return Book
5. Add Book
6. Add Member
7. Exit
Enter choice: 3
Enter Book ID: 101
Enter Member ID: 1
Book issued successfully!
*/
