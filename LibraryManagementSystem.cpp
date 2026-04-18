#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

int getValidInt() { // Validation
    int value;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a valid number: ";
    }
    return value;
}

class Book {
    int ID;
    string title;
    string author;
    bool avail_status = 1;
public:
    Book(int id, string title, string author) { this->ID = id; this->title = title; this->author = author; }
    Book(string title, string author) { this->title = title; this->author = author; this->ID = -1; }
    Book(int ID) { this->ID = ID; }
    
    void displayInfo();
    int getID() { return ID; }
    string getTitle() { return title; }
    bool getStatus() { return avail_status; }
    void borrowBook() { avail_status = 0; }
    void returnBook() { avail_status = 1; }
};

class Library {
    vector<Book> books; // Container to store all books
public:
    bool isDuplicateID(int);
    void addBook(Book);
    void addBook(int, string, string); 
    void displayAllBooks();
    void search(int);
    void search(string);
    void borrowBook(int);
    void returnBook(int);
};

int main() {
    Library l;
    int choice = 0;
    do {
        cout << "Library Management System\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book by ID\n";
        cout << "4. Search Book by Title\n";
        cout << "5. Borrow Book\n";
        cout << "6. Return Book\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: "; choice = getValidInt(); cout << endl;
        switch(choice) {
            case 1: { // Add Book
                int id;
                string title;
                string author;
                cout << "Enter Book ID: ";
                id = getValidInt();
                if(l.isDuplicateID(id)) {
                    cout << "Error: Book ID already exists!\n\n";
                    break;
                }
                cout << "Enter Title: ";
                cin.ignore();
                getline(cin, title);
                cout << "Enter Author: ";
                getline(cin, author);
                l.addBook(id, title, author);
                cout << "Book added successfully.\n\n";
                break;
            }
            
            case 2: { // Display All Books
                l.displayAllBooks();
                cout << endl;
                break;
            }
            case 3: { // Search By ID
                int id;
                cout << "Enter Book ID: ";
                id = getValidInt();
                l.search(id);
                cout << endl;
                break;
            }
            
            case 4: { // Search By Title
                string title;
                cout << "Enter Book Title: ";
                cin.ignore();
                getline(cin, title);
                l.search(title);
                cout << endl;
                break;
            }
            
            case 5: { // Borrow
                int id;
                cout << "Enter Book ID to borrow: ";
                id = getValidInt();
                l.borrowBook(id);
                cout << endl;
                break;
            }
            
            case 6: { // Return
                int id;
                cout << "Enter Book ID to return: ";
                id = getValidInt();
                l.returnBook(id);
                cout << endl;
                break;
            }
            
            case 7: {
                cout << "Exiting...\n";
                break;
            }
            default:
                cout << "Invalid choice!\n";
        }
    } while(choice != 7);
    return 0;
}

void Book::displayInfo() {
    cout << "Book ID: " << ID << endl;
    cout << "Title: " << title << endl;
    cout << "Author: " << author << endl;
    cout << "Status: " << (avail_status ? "Available" : "Borrowed") << endl;
}

// Checks if a book ID already exists in the library
bool Library::isDuplicateID(int id) {
    for(size_t i=0; i<books.size(); i++) {
        if(id == books[i].getID()) {
            return true;
        }
    }
    return false;
}

void Library::addBook(Book b) {
    books.push_back(b);
}

void Library::addBook(int id, string title, string author) {
    Book b(id, title, author);
    books.push_back(b);
}

void Library::displayAllBooks() {
    if(books.empty()) cout << "No books in the library.\n";
    for(size_t i=0; i<books.size(); i++) {
        books[i].displayInfo();
    }
}

void Library::search(int ID) {
    for(size_t i=0; i<books.size(); i++) {
        if(ID == books[i].getID()) {
            books[i].displayInfo();
            return;
        }
    }
    cout << "Book Not Found\n";
}

void Library::search(string title) {
    bool found = false;
    for(size_t i=0; i<books.size(); i++) {
        if(title == books[i].getTitle()) {
            books[i].displayInfo();
            found = true;
        }
    }
    if (!found) {
        cout << "Book Not Found.\n";
    }
}

void Library::borrowBook(int id) {
    for(size_t i=0; i<books.size(); i++) {
        if(id == books[i].getID()) {
            if(books[i].getStatus() == 1) {
                books[i].borrowBook();
                cout << "Book borrowed successfully.\n";
            } 
            else {
                cout << "Book Already Borrowed!\n";
            }
            return;
        }
    }
    cout << "Book Not Found.\n";
}

void Library::returnBook(int id) {
    for(size_t i=0; i<books.size(); i++) {
        if(id == books[i].getID()) {
            if(books[i].getStatus() == 0) {
                books[i].returnBook();
                cout << "Book returned successfully.\n";
            } 
            else {
                cout << "Book was not borrowed.\n";
            }
            return;
        }
    }
    cout << "Book Not Found.\n";
}