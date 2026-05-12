// ================================================================
//  TEST SUITE — Library Management System
//  Covers: Unit | Integration | Black-Box | White-Box | Regression
// ================================================================

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
using namespace std;

// ────────────────────────────────────────────────────────────────
//  PRODUCTION CODE (copied verbatim so tests are self-contained)
// ────────────────────────────────────────────────────────────────
class Book {
private:
    int id; string title; bool borrowed;
public:
    Book(int i, string t) : id(i), title(t), borrowed(false) {}
    int    getId()      { return id; }
    string getTitle()   { return title; }
    bool   isBorrowed() { return borrowed; }
    bool borrowBook()  { if (borrowed)  return false; borrowed = true;  return true; }
    bool returnBook()  { if (!borrowed) return false; borrowed = false; return true; }
    void display() {
        cout << id << " - " << title;
        cout << (borrowed ? " (Borrowed)" : " (Available)") << endl;
    }
};

class Member {
private:
    int id; string name;
public:
    Member(int i, string n) : id(i), name(n) {}
    int    getId()   { return id; }
    string getName() { return name; }
};

class Library {
private:
    vector<Book> books;
    vector<Member> members;
public:
    void addBook(Book b)     { books.push_back(b); }
    void addMember(Member m) { members.push_back(m); }
    void listBooks() {
        cout << "\nBOOK LIST\n";
        for (int i = 0; i < (int)books.size(); i++) books[i].display();
    }
    bool borrowBook(int bookId) {
        for (int i = 0; i < (int)books.size(); i++)
            if (books[i].getId() == bookId) return books[i].borrowBook();
        return false;
    }
    bool returnBook(int bookId) {
        for (int i = 0; i < (int)books.size(); i++)
            if (books[i].getId() == bookId) return books[i].returnBook();
        return false;
    }
};


// ────────────────────────────────────────────────────────────────
//  MINI TEST FRAMEWORK
// ────────────────────────────────────────────────────────────────
struct TestResult {
    string id, category, objective, input, steps, expected, actual;
    bool   passed;
};

vector<TestResult> results;

void runTest(const string& id, const string& category,
             const string& objective, const string& input,
             const string& steps,    const string& expected,
             bool condition,         const string& actual) {
    results.push_back({id, category, objective, input, steps,
                       expected, actual, condition});
    string tag = condition ? "[PASS]" : "[FAIL]";
    cout << tag << " " << id << " - " << objective << "\n";
}


// ================================================================
//  1. UNIT TESTS — each method tested in isolation
// ================================================================
void runUnitTests() {
    cout << "\n─── UNIT TESTS ─────────────────────────────\n";

    // UT-01
    Book b1(1, "Clean Code");
    runTest("UT-01","Unit",
        "Book initial borrow state is false",
        "Book(1, \"Clean Code\")",
        "Construct Book; call isBorrowed()",
        "false",
        b1.isBorrowed() == false,
        b1.isBorrowed() ? "true" : "false");

    // UT-02
    Book b2(2, "Design Patterns");
    bool r = b2.borrowBook();
    runTest("UT-02","Unit",
        "borrowBook() on available book returns true",
        "Book(2,...), not borrowed",
        "Call borrowBook() on fresh book",
        "true",
        r == true,
        r ? "true" : "false");

    // UT-03
    Book b3(3, "C++ Basics");
    b3.borrowBook();                  // first borrow
    bool r2 = b3.borrowBook();        // second borrow
    runTest("UT-03","Unit",
        "borrowBook() on already-borrowed book returns false",
        "Book already borrowed; call borrowBook() again",
        "Borrow once; call borrowBook() a second time",
        "false",
        r2 == false,
        r2 ? "true" : "false");

    // UT-04
    Book b4(4, "Refactoring");
    b4.borrowBook();
    bool r3 = b4.returnBook();
    runTest("UT-04","Unit",
        "returnBook() on a borrowed book returns true",
        "Book in borrowed state",
        "Borrow book; then call returnBook()",
        "true",
        r3 == true,
        r3 ? "true" : "false");

    // UT-05
    Book b5(5, "SICP");
    bool r4 = b5.returnBook();       // never borrowed
    runTest("UT-05","Unit",
        "returnBook() on non-borrowed book returns false",
        "Fresh book (borrowed == false)",
        "Call returnBook() without prior borrowBook()",
        "false",
        r4 == false,
        r4 ? "true" : "false");

    // UT-06
    Book b6(42, "Test Driven Dev");
    runTest("UT-06","Unit",
        "getId() returns correct ID",
        "Book(42, ...)",
        "Construct Book with id=42; call getId()",
        "42",
        b6.getId() == 42,
        to_string(b6.getId()));

    // UT-07
    Book b7(7, "The Pragmatic Programmer");
    runTest("UT-07","Unit",
        "getTitle() returns correct title string",
        "Book(7, \"The Pragmatic Programmer\")",
        "Construct Book; call getTitle()",
        "\"The Pragmatic Programmer\"",
        b7.getTitle() == "The Pragmatic Programmer",
        "\"" + b7.getTitle() + "\"");

    // UT-08
    Member m1(10, "Ali");
    runTest("UT-08","Unit",
        "Member::getId() returns correct ID",
        "Member(10, \"Ali\")",
        "Construct Member; call getId()",
        "10",
        m1.getId() == 10,
        to_string(m1.getId()));

    // UT-09
    Member m2(11, "Ayse");
    runTest("UT-09","Unit",
        "Member::getName() returns correct name",
        "Member(11, \"Ayse\")",
        "Construct Member; call getName()",
        "\"Ayse\"",
        m2.getName() == "Ayse",
        "\"" + m2.getName() + "\"");
}


// ================================================================
//  2. INTEGRATION TESTS — classes working together
// ================================================================
void runIntegrationTests() {
    cout << "\n─── INTEGRATION TESTS ───────────────────────\n";

    // IT-01
    {
        Library lib;
        lib.addBook(Book(1, "Clean Code"));
        bool ok = lib.borrowBook(1);
        runTest("IT-01","Integration",
            "Library finds book by ID and borrows it",
            "Library with Book(1); borrowBook(1)",
            "Add book to library; call borrowBook(1)",
            "true",
            ok == true,
            ok ? "true" : "false");
    }

    // IT-02
    {
        Library lib;
        lib.addBook(Book(2, "Design Patterns"));
        lib.borrowBook(2);
        bool ok = lib.returnBook(2);
        runTest("IT-02","Integration",
            "Library finds book by ID and returns it",
            "Book(2) borrowed; returnBook(2)",
            "Add book; borrow it; call returnBook(2)",
            "true",
            ok == true,
            ok ? "true" : "false");
    }

    // IT-03
    {
        Library lib;
        lib.addBook(Book(1, "Clean Code"));
        lib.addBook(Book(2, "Design Patterns"));
        bool b1 = lib.borrowBook(1);
        bool b2 = lib.borrowBook(2);
        bool r1 = lib.returnBook(1);
        bool b1again = lib.borrowBook(1); // re-borrow after return
        runTest("IT-03","Integration",
            "Borrow → Return → Re-borrow cycle works correctly",
            "Two books; borrow both; return #1; re-borrow #1",
            "Add books; borrowBook(1); borrowBook(2); returnBook(1); borrowBook(1)",
            "true (re-borrow succeeds)",
            b1 && b2 && r1 && b1again,
            (b1 && b2 && r1 && b1again) ? "true" : "false");
    }

    // IT-04
    {
        Library lib;
        lib.addBook(Book(1, "Clean Code"));
        bool ok = lib.borrowBook(99); // ID does not exist
        runTest("IT-04","Integration",
            "Library returns false for non-existent book ID",
            "Library with Book(1); borrowBook(99)",
            "Add Book(1); call borrowBook(99)",
            "false",
            ok == false,
            ok ? "true" : "false");
    }

    // IT-05
    {
        Library lib;
        lib.addMember(Member(1, "Ali"));
        lib.addBook(Book(1, "Clean Code"));
        bool ok = lib.borrowBook(1);
        runTest("IT-05","Integration",
            "Member and Book coexist; borrow operation succeeds",
            "Library with Member(1) and Book(1)",
            "Add member and book; borrowBook(1)",
            "true",
            ok == true,
            ok ? "true" : "false");
    }
}


// ================================================================
//  3. BLACK-BOX TESTS — based on inputs/outputs, not internals
// ================================================================
void runBlackBoxTests() {
    cout << "\n─── BLACK-BOX TESTS ─────────────────────────\n";

    // BB-01
    {
        Library lib;
        lib.addBook(Book(1, "Clean Code"));
        runTest("BB-01","Black-Box",
            "Borrow valid, available book succeeds",
            "Book ID = 1 (available)",
            "Call borrowBook(1) on a library containing Book(1)",
            "true",
            lib.borrowBook(1) == true,
            "true");
    }

    // BB-02
    {
        Library lib;
        lib.addBook(Book(1, "Clean Code"));
        runTest("BB-02","Black-Box",
            "Borrow with invalid (non-existent) book ID fails",
            "Book ID = 999 (does not exist)",
            "Call borrowBook(999) on a library with only Book(1)",
            "false",
            lib.borrowBook(999) == false,
            "false");
    }

    // BB-03
    {
        Library lib;
        lib.addBook(Book(1, "Clean Code"));
        lib.borrowBook(1);             // already borrowed
        bool result = lib.borrowBook(1);
        runTest("BB-03","Black-Box",
            "Borrow an already-borrowed book fails",
            "Book ID = 1 (currently borrowed)",
            "Borrow Book(1); attempt to borrow Book(1) again",
            "false",
            result == false,
            result ? "true" : "false");
    }

    // BB-04
    {
        Library lib;
        lib.addBook(Book(2, "Design Patterns"));
        lib.borrowBook(2);
        runTest("BB-04","Black-Box",
            "Return a currently-borrowed book succeeds",
            "Book ID = 2 (borrowed)",
            "Borrow Book(2); call returnBook(2)",
            "true",
            lib.returnBook(2) == true,
            "true");
    }

    // BB-05
    {
        Library lib;
        lib.addBook(Book(3, "C++ Basics"));
        // never borrowed
        bool result = lib.returnBook(3);
        runTest("BB-05","Black-Box",
            "Return a book that was never borrowed fails",
            "Book ID = 3 (available, not borrowed)",
            "Add Book(3); immediately call returnBook(3)",
            "false",
            result == false,
            result ? "true" : "false");
    }
}


// ================================================================
//  4. WHITE-BOX TESTS — internal branches and logic paths
// ================================================================
void runWhiteBoxTests() {
    cout << "\n─── WHITE-BOX TESTS ─────────────────────────\n";

    // WB-01  borrowBook() — true branch (borrowed == false)
    {
        Book b(1, "X");
        bool r = b.borrowBook();
        runTest("WB-01","White-Box",
            "borrowBook() true-branch: sets borrowed=true and returns true",
            "Book with borrowed=false",
            "Call borrowBook(); verify return value AND state",
            "return=true, isBorrowed()=true",
            r == true && b.isBorrowed() == true,
            string("return=") + (r?"true":"false") +
            ", isBorrowed()=" + (b.isBorrowed()?"true":"false"));
    }

    // WB-02  borrowBook() — false branch (borrowed == true)
    {
        Book b(1, "X");
        b.borrowBook();               // set borrowed = true
        bool r = b.borrowBook();      // should hit the guard
        runTest("WB-02","White-Box",
            "borrowBook() false-branch: returns false, state unchanged",
            "Book with borrowed=true",
            "Borrow once to set state; call borrowBook() again",
            "return=false, isBorrowed()=true",
            r == false && b.isBorrowed() == true,
            string("return=") + (r?"true":"false") +
            ", isBorrowed()=" + (b.isBorrowed()?"true":"false"));
    }

    // WB-03  returnBook() — true branch (borrowed == true)
    {
        Book b(1, "X");
        b.borrowBook();
        bool r = b.returnBook();
        runTest("WB-03","White-Box",
            "returnBook() true-branch: sets borrowed=false and returns true",
            "Book with borrowed=true",
            "Borrow book; call returnBook(); check return & state",
            "return=true, isBorrowed()=false",
            r == true && b.isBorrowed() == false,
            string("return=") + (r?"true":"false") +
            ", isBorrowed()=" + (b.isBorrowed()?"true":"false"));
    }

    // WB-04  returnBook() — false branch (borrowed == false)
    {
        Book b(1, "X");
        bool r = b.returnBook();      // never borrowed
        runTest("WB-04","White-Box",
            "returnBook() false-branch: returns false, state unchanged",
            "Book with borrowed=false",
            "Call returnBook() on fresh book; check return & state",
            "return=false, isBorrowed()=false",
            r == false && b.isBorrowed() == false,
            string("return=") + (r?"true":"false") +
            ", isBorrowed()=" + (b.isBorrowed()?"true":"false"));
    }

    // WB-05  Library loop — match found early (first book)
    {
        Library lib;
        lib.addBook(Book(1, "First"));
        lib.addBook(Book(2, "Second"));
        lib.addBook(Book(3, "Third"));
        bool r = lib.borrowBook(1);   // should match on first iteration
        runTest("WB-05","White-Box",
            "Library search loop exits on first iteration when ID matches",
            "3-book library; borrowBook(1)",
            "Add books 1,2,3; call borrowBook(1) (match at index 0)",
            "true (loop exits early on first element)",
            r == true,
            r ? "true" : "false");
    }

    // WB-06  Library loop — no match (full traversal, return false)
    {
        Library lib;
        lib.addBook(Book(1, "First"));
        lib.addBook(Book(2, "Second"));
        bool r = lib.borrowBook(50);  // traverses all, no match
        runTest("WB-06","White-Box",
            "Library search loop traverses all books and returns false on no match",
            "2-book library; borrowBook(50)",
            "Add books 1,2; call borrowBook(50); loop exhausts without match",
            "false",
            r == false,
            r ? "true" : "false");
    }
}


// ================================================================
//  5. REGRESSION TESTS — re-verify core behaviour after changes
// ================================================================
void runRegressionTests() {
    cout << "\n─── REGRESSION TESTS ────────────────────────\n";

    // RT-01  Basic borrow still works (guards previous behaviour)
    {
        Library lib;
        lib.addBook(Book(1, "Clean Code"));
        runTest("RT-01","Regression",
            "Core borrow functionality still works after any refactor",
            "Book(1) in fresh library",
            "Add book; call borrowBook(1)",
            "true",
            lib.borrowBook(1) == true,
            "true");
    }

    // RT-02  Borrow → Return → Borrow (full round-trip)
    {
        Library lib;
        lib.addBook(Book(1, "Clean Code"));
        lib.borrowBook(1);
        lib.returnBook(1);
        bool ok = lib.borrowBook(1);
        runTest("RT-02","Regression",
            "Book available again after full borrow-return cycle",
            "Borrow(1) → Return(1) → Borrow(1)",
            "borrow; return; attempt borrow again",
            "true (second borrow succeeds)",
            ok == true,
            ok ? "true" : "false");
    }

    // RT-03  Duplicate borrow guard still blocks after state reset
    {
        Library lib;
        lib.addBook(Book(1, "Clean Code"));
        lib.borrowBook(1);            // first borrow
        bool ok = lib.borrowBook(1); // should still be blocked
        runTest("RT-03","Regression",
            "Double-borrow guard remains effective after state changes",
            "Book(1) borrowed; attempt second borrow",
            "Borrow once; immediately borrow again",
            "false",
            ok == false,
            ok ? "true" : "false");
    }

    // RT-04  Other books unaffected when one is borrowed
    {
        Library lib;
        lib.addBook(Book(1, "Clean Code"));
        lib.addBook(Book(2, "Design Patterns"));
        lib.borrowBook(1);           // borrow only book 1
        bool ok = lib.borrowBook(2); // book 2 must still be available
        runTest("RT-04","Regression",
            "Borrowing one book does not affect availability of others",
            "borrow Book(1); then borrow Book(2)",
            "Add 2 books; borrowBook(1); borrowBook(2)",
            "true (Book 2 still available)",
            ok == true,
            ok ? "true" : "false");
    }

    // RT-05  returnBook on wrong ID still returns false
    {
        Library lib;
        lib.addBook(Book(1, "Clean Code"));
        lib.borrowBook(1);
        bool ok = lib.returnBook(99); // wrong ID
        runTest("RT-05","Regression",
            "returnBook() with wrong ID still returns false after refactor",
            "Book(1) borrowed; call returnBook(99)",
            "Borrow Book(1); call returnBook(99)",
            "false",
            ok == false,
            ok ? "true" : "false");
    }
}


// ================================================================
//  SUMMARY
// ================================================================
void printSummary() {
    int passed = 0, failed = 0;
    for (auto& r : results) r.passed ? ++passed : ++failed;

    cout << "\n════════════════════════════════════════════\n";
    cout << "  TEST SUMMARY\n";
    cout << "════════════════════════════════════════════\n";
    cout << "  Total  : " << results.size() << "\n";
    cout << "  Passed : " << passed         << "\n";
    cout << "  Failed : " << failed         << "\n";
    cout << "════════════════════════════════════════════\n";

    // Per-category breakdown
    vector<string> cats = {"Unit","Integration","Black-Box","White-Box","Regression"};
    for (auto& cat : cats) {
        int p = 0, f = 0;
        for (auto& r : results)
            if (r.category == cat) r.passed ? ++p : ++f;
        cout << "  " << left << setw(14) << cat
             << " Pass=" << p << "  Fail=" << f << "\n";
    }
    cout << "════════════════════════════════════════════\n";
}


int main() {
    cout << "============================================\n";
    cout << "  LIBRARY MANAGEMENT SYSTEM — TEST SUITE\n";
    cout << "============================================\n";

    runUnitTests();
    runIntegrationTests();
    runBlackBoxTests();
    runWhiteBoxTests();
    runRegressionTests();
    printSummary();

    return 0;
}
