#include <iostream>
#include <vector>
#include <string>

using namespace std;

// ================= BOOK CLASS =================
class Book {
private:
    int id;
    string title;
    bool borrowed;

public:
    Book(int i, string t) {
        id = i;
        title = t;
        borrowed = false;
    }

    int getId() {
        return id;
    }

    string getTitle() {
        return title;
    }

    bool isBorrowed() {
        return borrowed;
    }

    bool borrowBook() {
        if (borrowed)
            return false;

        borrowed = true;
        return true;
    }

    bool returnBook() {
        if (!borrowed)
            return false;

        borrowed = false;
        return true;
    }

    void display() {
        cout << id << " - " << title;

        if (borrowed)
            cout << " (Borrowed)";
        else
            cout << " (Available)";

        cout << endl;
    }
};

// ================= MEMBER CLASS =================
class Member {
private:
    int id;
    string name;

public:
    Member(int i, string n) {
        id = i;
        name = n;
    }

    int getId() {
        return id;
    }

    string getName() {
        return name;
    }
};

// ================= LIBRARY CLASS =================
class Library {
private:
    vector<Book> books;
    vector<Member> members;

public:
    void addBook(Book b) {
        books.push_back(b);
    }

    void addMember(Member m) {
        members.push_back(m);
    }

    void listBooks() {
        cout << "\nBOOK LIST\n";

        for (int i = 0; i < books.size(); i++) {
            books[i].display();
        }
    }

    bool borrowBook(int bookId) {
        for (int i = 0; i < books.size(); i++) {

            if (books[i].getId() == bookId) {
                return books[i].borrowBook();
            }
        }

        return false;
    }

    bool returnBook(int bookId) {
        for (int i = 0; i < books.size(); i++) {

            if (books[i].getId() == bookId) {
                return books[i].returnBook();
            }
        }

        return false;
    }
};

// ================================================================
//----------unit tests--------------------

//test for borrowing available books
void testBorrowAvailableBook(){
    Library lib;
    lib.addBook(Book(1, "Clean Code"));
    bool expected = true;
    bool actual = lib.borrowBook(1);

    if (actual == expected){
        cout << "testBorrowAvailableBook passed \n" << endl;
    } else {
        cout << "testBorrowAvailableBook failed: expected\n " << expected << " but got " << actual << endl;
    }
}

//test for borrowing already borrowed books
void testBorrowAlreadyBorrowedBook(){
    Library lib;
    lib.addBook(Book(1, "Clean Code"));
    lib.borrowBook(1); 
    bool expected = false; 
    bool actual = lib.borrowBook(1);

    if (actual == expected){
        cout << "testBorrowAlreadyBorrowedBook passed \n" << endl;
    } else {
        cout << "testBorrowAlreadyBorrowedBook failed: expected\n " << expected << " but got " << actual << endl;
    }
}

//test for returning borrowed books
void testReturnBorrowedBook(){
    Library lib;
    lib.addBook(Book(1, "Clean Code"));
    lib.borrowBook(1); 
    bool expected = true; 
    bool actual = lib.returnBook(1);

    if (actual == expected){
        cout << "testReturnBorrowedBook passed \n" << endl;
    } else {
        cout << "testReturnBorrowedBook failed: expected\n " << expected << " but got " << actual << endl;
    }
}

//test for returning already returned books
void testReturnAlreadyReturnedBook(){
    Library lib;
    lib.addBook(Book(1, "Clean Code"));
    bool expected = false; 
    bool actual = lib.returnBook(1);

    if (actual == expected){
        cout << "testReturnAlreadyReturnedBook passed \n" << endl;
    } else {
        cout << "testReturnAlreadyReturnedBook failed: expected\n " << expected << " but got " << actual << endl;
    }
}

//test for borrowing non-existent books
void testBorrowNonExistentBook(){
    Library lib;
    lib.addBook(Book(1, "Clean Code"));
    bool expected = false; 
    bool actual = lib.borrowBook(99);

    if (actual == expected){
        cout << "testBorrowNonExistentBook passed \n" << endl;
    } else {
        cout << "testBorrowNonExistentBook failed: expected\n " << expected << " but got " << actual << endl;
    }
}

//-------integration test-----------
void testBorrowReturnCycle(){
    Library lib;
    lib.addBook(Book(1, "Clean Code"));
    bool borrowExpected = true; 
    bool borrowActual = lib.borrowBook(1);
    bool returnExpected = true; 
    bool returnActual = lib.returnBook(1);

    if (borrowActual == borrowExpected && returnActual == returnExpected){
        cout << "testBorrowReturnCycle passed \n" << endl;
    } else {
        cout << "testBorrowReturnCycle failed: expected\n borrow: " << borrowExpected << " but got " << borrowActual
             << "\n return: " << returnExpected << " but got " << returnActual << endl;
    }
}

//----------black- box test----------
//test for borrowing books with valid ID
void testBorrowBookWithValidID(){
    Library lib;
    lib.addBook(Book(1, "Clean Code"));
    bool expected = true; 
    bool actual = lib.borrowBook(1);

    if (actual == expected){
        cout << "testBorrowBookWithValidID passed \n" << endl;
    } else {
        cout << "testBorrowBookWithValidID failed: expected\n " << expected << " but got " << actual << endl;
    }
}

//test for borrowing books with invalid ID
void testBorrowBookWithInvalidID(){
    Library lib;
    lib.addBook(Book(1, "Clean Code"));
    bool expected = false; 
    bool actual = lib.borrowBook(999);

    if (actual == expected){
        cout << "testBorrowBookWithInvalidID passed \n" << endl;
    } else {
        cout << "testBorrowBookWithInvalidID failed: expected\n " << expected << " but got " << actual << endl;
    }
}


// ================= MAIN FUNCTION =================
// int main() {

//     Library lib;

//     // Add sample books
//     lib.addBook(Book(1, "Clean Code"));
//     lib.addBook(Book(2, "Design Patterns"));
//     lib.addBook(Book(3, "C++ Basics"));

//     // Add sample members
//     lib.addMember(Member(1, "Ali"));
//     lib.addMember(Member(2, "Ayse"));

//     int choice;

//     do {
//         cout << "\n===== LIBRARY MENU =====\n";
//         cout << "1. Show Books\n";
//         cout << "2. Borrow Book\n";
//         cout << "3. Return Book\n";
//         cout << "0. Exit\n";
//         cout << "Choice: ";
//         cin >> choice;

//         if (choice == 1) {

//             lib.listBooks();

//         } else if (choice == 2) {

//             int id;
//             cout << "Enter Book ID: ";
//             cin >> id;

//             if (lib.borrowBook(id))
//                 cout << "Book borrowed successfully.\n";
//             else
//                 cout << "Borrow failed.\n";

//         } else if (choice == 3) {

//             int id;
//             cout << "Enter Book ID: ";
//             cin >> id;

//             if (lib.returnBook(id))
//                 cout << "Book returned successfully.\n";
//             else
//                 cout << "Return failed.\n";
//         }

//     } while (choice != 0);

//     cout << "Goodbye!\n";

//     return 0;
// }