#include <iostream>
#include <string>
using namespace std;


class Book {
public:
    string id;     
    string title; 
    string author;
    int available;
    
    Book(string i, string t, string a) {
        id = i;
        title = t;
        author = a;
        available = 1;
    }
    
    void show() {
        cout << "\nBook: " << title << endl;
        cout << "ID: " << id << endl;
        cout << "Author: " << author << endl;
        if (available == 1)
            cout << "Status: Available" << endl;
        else
            cout << "Status: Borrowed" << endl;
    }
};

class User {
public:
    string id;      // User ID
    string name;
    int bookCount;  
    
    User(string i, string n) {
        id = i;
        name = n;
        bookCount = 0;
    }
    
    void show() {
        cout << "\nUser: " << name << endl;
        cout << "ID: " << id << endl;
        cout << "Books: " << bookCount << endl;
    }
};

class Library {
private:
    Book* books[10];  // 10 books max
    User* users[10];  // 10 users max
    int bookCount;
    int userCount;
    
public:
    Library() {
        bookCount = 0;
        userCount = 0;
    }
    
    // Add book
    void addBook() {
        if (bookCount >= 10) {
            cout << "Library full!" << endl;
            return;
        }
        
        string id, title, author;
        cout << "\nEnter book ID: ";
        getline(cin, id);
        cout << "Enter title: ";
        getline(cin, title);
        cout << "Enter author: ";
        getline(cin, author);
        
        books[bookCount] = new Book(id, title, author);
        bookCount++;
        cout << "Book added!" << endl;
    }
    
    // Add user
    void addUser() {
        if (userCount >= 10) {
            cout << "Too many users!" << endl;
            return;
        }
        
        string id, name;
        cout << "\nEnter user ID: ";
        getline(cin, id);
        cout << "Enter name: ";
        getline(cin, name);
        
        users[userCount] = new User(id, name);
        userCount++;
        cout << "User added!" << endl;
    }
    
    // Show books
    void showBooks() {
        cout << "\n=== BOOKS ===" << endl;
        for (int i = 0; i < bookCount; i++) {
            books[i]->show();
        }
    }
    
    // Show users
    void showUsers() {
        cout << "\n=== USERS ===" << endl;
        for (int i = 0; i < userCount; i++) {
            users[i]->show();
        }
    }
    
    // Find book
    Book* findBook(string id) {
        for (int i = 0; i < bookCount; i++) {
            if (books[i]->id == id) {
                return books[i];
            }
        }
        return NULL;
    }
    
    // Find user
    User* findUser(string id) {
        for (int i = 0; i < userCount; i++) {
            if (users[i]->id == id) {
                return users[i];
            }
        }
        return NULL;
    }
    
    // Borrow 
    void borrow() {
        string userId, bookId;
        cout << "\nEnter user ID: ";
        getline(cin, userId);
        cout << "Enter book ID: ";
        getline(cin, bookId);
        
        User* user = findUser(userId);
        Book* book = findBook(bookId);
        
        if (user == NULL || book == NULL) {
            cout << "Not found!" << endl;
            return;
        }
        
        if (book->available == 0) {
            cout << "Book already borrowed!" << endl;
            return;
        }
        
        book->available = 0;
        user->bookCount++;
        cout << "Book borrowed!" << endl;
    }
    
    // Return 
    void returnBook() {
        string userId, bookId;
        cout << "\nEnter user ID: ";
        getline(cin, userId);
        cout << "Enter book ID: ";
        getline(cin, bookId);
        
        User* user = findUser(userId);
        Book* book = findBook(bookId);
        
        if (user == NULL || book == NULL) {
            cout << "Not found!" << endl;
            return;
        }
        
        if (book->available == 1) {
            cout << "Book wasn't borrowed!" << endl;
            return;
        }
        
        book->available = 1;
        user->bookCount--;
        cout << "Book returned!" << endl;
    }
    
  //Search
    void search() {
        string word;
        cout << "\nEnter book ID or title: ";
        getline(cin, word);
        
        int found = 0;
        for (int i = 0; i < bookCount; i++) {
            if (books[i]->id == word || books[i]->title.find(word) != string::npos) {
                books[i]->show();
                found = 1;
            }
        }
        
        if (found == 0) {
            cout << "No book found." << endl;
        }
    }
};

int main() {
    Library lib;
    int choice;
    
    cout << " LIBRARY " << endl;
    
    do {
        cout << "\n1. Add book" << endl;
        cout << "2. Add user" << endl;
        cout << "3. Show books" << endl;
        cout << "4. Show users" << endl;
        cout << "5. Borrow book" << endl;
        cout << "6. Return book" << endl;
        cout << "7. Search book" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;
        cin.ignore();
        
        switch(choice) {
            case 1: lib.addBook(); break;
            case 2: lib.addUser(); break;
            case 3: lib.showBooks(); break;
            case 4: lib.showUsers(); break;
            case 5: lib.borrow(); break;
            case 6: lib.returnBook(); break;
            case 7: lib.search(); break;
            case 0: cout << "Bye!" << endl; break;
            default: cout << "Wrong choice!" << endl;
        }
    } while(choice != 0);
    
    return 0;
}
