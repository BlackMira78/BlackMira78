// ============================================================
//  Library Management System
//  Demonstrates: multiple classes, methods, input validation,
//  decision logic, and interaction between components.
// ============================================================

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <limits>

// ────────────────────────────────────────────────────────────
//  CLASS: Book
//  Represents a single book in the library catalogue.
// ────────────────────────────────────────────────────────────
class Book {
private:
    int         id;
    std::string title;
    std::string author;
    int         year;
    bool        checkedOut;
    std::string borrowerName;

public:
    // Constructor with basic validation
    Book(int id, const std::string& title,
         const std::string& author, int year)
        : id(id), title(title), author(author),
          year(year), checkedOut(false), borrowerName("") {}

    // ── Getters ──────────────────────────────────────────────
    int         getId()          const { return id; }
    std::string getTitle()       const { return title; }
    std::string getAuthor()      const { return author; }
    int         getYear()        const { return year; }
    bool        isCheckedOut()   const { return checkedOut; }
    std::string getBorrower()    const { return borrowerName; }

    // ── Checkout / Return logic ───────────────────────────────
    bool checkOut(const std::string& borrower) {
        if (checkedOut) return false;          // already borrowed
        checkedOut   = true;
        borrowerName = borrower;
        return true;
    }

    bool returnBook() {
        if (!checkedOut) return false;         // wasn't borrowed
        checkedOut   = false;
        borrowerName = "";
        return true;
    }

    // ── Display ───────────────────────────────────────────────
    void display() const {
        std::cout << std::left
                  << "[" << std::setw(3) << id << "] "
                  << std::setw(30) << title
                  << std::setw(20) << author
                  << std::setw(6)  << year
                  << (checkedOut ? "  CHECKED OUT (by " + borrowerName + ")"
                                 : "  Available")
                  << "\n";
    }
};


// ────────────────────────────────────────────────────────────
//  CLASS: Member
//  Represents a registered library member.
// ────────────────────────────────────────────────────────────
class Member {
private:
    int         memberId;
    std::string name;
    std::string email;
    std::vector<int> borrowedBookIds;   // tracks which book IDs are held

public:
    static const int MAX_BOOKS = 3;     // borrow limit per member

    Member(int memberId, const std::string& name, const std::string& email)
        : memberId(memberId), name(name), email(email) {}

    // ── Getters ──────────────────────────────────────────────
    int         getMemberId() const { return memberId; }
    std::string getName()     const { return name; }
    std::string getEmail()    const { return email; }
    int         bookCount()   const { return (int)borrowedBookIds.size(); }

    bool canBorrow() const { return bookCount() < MAX_BOOKS; }

    // ── Borrow / Return tracking ──────────────────────────────
    void addBook(int bookId)    { borrowedBookIds.push_back(bookId); }
    void removeBook(int bookId) {
        borrowedBookIds.erase(
            std::remove(borrowedBookIds.begin(), borrowedBookIds.end(), bookId),
            borrowedBookIds.end());
    }

    bool hasBorrowed(int bookId) const {
        return std::find(borrowedBookIds.begin(),
                         borrowedBookIds.end(), bookId)
               != borrowedBookIds.end();
    }

    // ── Display ───────────────────────────────────────────────
    void display() const {
        std::cout << std::left
                  << "[" << std::setw(3) << memberId << "] "
                  << std::setw(20) << name
                  << std::setw(25) << email
                  << "Books held: " << bookCount()
                  << "/" << MAX_BOOKS << "\n";
    }
};


// ────────────────────────────────────────────────────────────
//  CLASS: Library
//  Manages the collection of books and members; contains the
//  core business logic and acts as the system's controller.
// ────────────────────────────────────────────────────────────
class Library {
private:
    std::string          name;
    std::vector<Book>    books;
    std::vector<Member>  members;
    int                  nextBookId;
    int                  nextMemberId;

    // ── Private helpers ───────────────────────────────────────
    Book* findBook(int id) {
        for (auto& b : books)
            if (b.getId() == id) return &b;
        return nullptr;
    }

    Member* findMember(int id) {
        for (auto& m : members)
            if (m.getMemberId() == id) return &m;
        return nullptr;
    }

    void printDivider(char c = '-', int width = 70) const {
        std::cout << std::string(width, c) << "\n";
    }

public:
    Library(const std::string& name)
        : name(name), nextBookId(1), nextMemberId(1) {}

    // ── Seed some initial data ────────────────────────────────
    void seedData() {
        addBook("The Pragmatic Programmer", "David Thomas",    1999);
        addBook("Clean Code",               "Robert C. Martin",2008);
        addBook("Design Patterns",          "Gang of Four",    1994);
        addBook("The C++ Programming Lang", "Bjarne Stroustrup",2013);
        addBook("Refactoring",              "Martin Fowler",   2018);

        addMember("Alice Johnson", "alice@example.com");
        addMember("Bob Smith",     "bob@example.com");
        addMember("Carol White",   "carol@example.com");
    }

    // ── Add book ──────────────────────────────────────────────
    void addBook(const std::string& title,
                 const std::string& author, int year) {
        books.emplace_back(nextBookId++, title, author, year);
        std::cout << "  ✔ Book added successfully.\n";
    }

    // ── Add member ────────────────────────────────────────────
    void addMember(const std::string& name, const std::string& email) {
        members.emplace_back(nextMemberId++, name, email);
        std::cout << "  ✔ Member registered successfully.\n";
    }

    // ── List all books ────────────────────────────────────────
    void listBooks() const {
        printDivider('=');
        std::cout << "  " << name << " — Book Catalogue\n";
        printDivider('=');
        if (books.empty()) {
            std::cout << "  No books in catalogue.\n";
        } else {
            std::cout << std::left
                      << "  " << std::setw(5)  << "ID"
                      << std::setw(30) << "Title"
                      << std::setw(20) << "Author"
                      << std::setw(6)  << "Year"
                      << "  Status\n";
            printDivider();
            for (const auto& b : books) {
                std::cout << "  ";
                b.display();
            }
        }
        printDivider();
    }

    // ── List all members ──────────────────────────────────────
    void listMembers() const {
        printDivider('=');
        std::cout << "  " << name << " — Members\n";
        printDivider('=');
        if (members.empty()) {
            std::cout << "  No registered members.\n";
        } else {
            std::cout << std::left
                      << "  " << std::setw(5)  << "ID"
                      << std::setw(20) << "Name"
                      << std::setw(25) << "Email"
                      << "Borrowed\n";
            printDivider();
            for (const auto& m : members) {
                std::cout << "  ";
                m.display();
            }
        }
        printDivider();
    }

    // ── Check out a book ──────────────────────────────────────
    void checkOutBook(int memberId, int bookId) {
        Member* member = findMember(memberId);
        Book*   book   = findBook(bookId);

        // Decision logic: validate both entities exist
        if (!member) {
            std::cout << "  ✘ Member ID " << memberId << " not found.\n";
            return;
        }
        if (!book) {
            std::cout << "  ✘ Book ID " << bookId << " not found.\n";
            return;
        }
        if (!member->canBorrow()) {
            std::cout << "  ✘ " << member->getName()
                      << " has reached the borrow limit ("
                      << Member::MAX_BOOKS << " books).\n";
            return;
        }
        if (!book->checkOut(member->getName())) {
            std::cout << "  ✘ \"" << book->getTitle()
                      << "\" is already checked out.\n";
            return;
        }

        member->addBook(bookId);
        std::cout << "  ✔ \"" << book->getTitle()
                  << "\" checked out to " << member->getName() << ".\n";
    }

    // ── Return a book ─────────────────────────────────────────
    void returnBook(int memberId, int bookId) {
        Member* member = findMember(memberId);
        Book*   book   = findBook(bookId);

        if (!member) {
            std::cout << "  ✘ Member ID " << memberId << " not found.\n";
            return;
        }
        if (!book) {
            std::cout << "  ✘ Book ID " << bookId << " not found.\n";
            return;
        }
        if (!member->hasBorrowed(bookId)) {
            std::cout << "  ✘ " << member->getName()
                      << " did not borrow this book.\n";
            return;
        }

        book->returnBook();
        member->removeBook(bookId);
        std::cout << "  ✔ \"" << book->getTitle()
                  << "\" returned by " << member->getName() << ". Thank you!\n";
    }

    // ── Search books by title or author ───────────────────────
    void searchBooks(const std::string& query) const {
        std::string lowerQuery = query;
        std::transform(lowerQuery.begin(), lowerQuery.end(),
                       lowerQuery.begin(), ::tolower);

        printDivider('=');
        std::cout << "  Search results for: \"" << query << "\"\n";
        printDivider('=');

        bool found = false;
        for (const auto& b : books) {
            std::string lTitle  = b.getTitle();
            std::string lAuthor = b.getAuthor();
            std::transform(lTitle.begin(),  lTitle.end(),  lTitle.begin(),  ::tolower);
            std::transform(lAuthor.begin(), lAuthor.end(), lAuthor.begin(), ::tolower);

            if (lTitle.find(lowerQuery) != std::string::npos ||
                lAuthor.find(lowerQuery) != std::string::npos) {
                std::cout << "  ";
                b.display();
                found = true;
            }
        }
        if (!found)
            std::cout << "  No books matched your query.\n";
        printDivider();
    }

    // ── Library summary statistics ────────────────────────────
    void summary() const {
        int checkedOut = 0;
        for (const auto& b : books)
            if (b.isCheckedOut()) ++checkedOut;

        printDivider('=');
        std::cout << "  " << name << " — Summary\n";
        printDivider('=');
        std::cout << "  Total books   : " << books.size()   << "\n"
                  << "  Available     : " << books.size() - checkedOut << "\n"
                  << "  Checked out   : " << checkedOut        << "\n"
                  << "  Total members : " << members.size()  << "\n";
        printDivider();
    }
};


// ────────────────────────────────────────────────────────────
//  Input validation helpers
// ────────────────────────────────────────────────────────────

// Reads an integer; loops until valid input is received.
int readInt(const std::string& prompt) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  ⚠  Invalid input. Please enter a number.\n";
    }
}

// Reads a non-empty string line.
std::string readLine(const std::string& prompt) {
    std::string line;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, line);
        if (!line.empty()) return line;
        std::cout << "  ⚠  Input cannot be empty.\n";
    }
}

// Validates a publication year (reasonable range).
int readYear(const std::string& prompt) {
    while (true) {
        int y = readInt(prompt);
        if (y >= 1000 && y <= 2100) return y;
        std::cout << "  ⚠  Please enter a valid year (1000–2100).\n";
    }
}


// ────────────────────────────────────────────────────────────
//  Main menu and entry point
// ────────────────────────────────────────────────────────────
void printMenu() {
    std::cout << "\n"
              << "  ╔══════════════════════════════════╗\n"
              << "  ║     Library Management System    ║\n"
              << "  ╠══════════════════════════════════╣\n"
              << "  ║  1. List all books               ║\n"
              << "  ║  2. List all members             ║\n"
              << "  ║  3. Add a new book               ║\n"
              << "  ║  4. Register a new member        ║\n"
              << "  ║  5. Check out a book             ║\n"
              << "  ║  6. Return a book                ║\n"
              << "  ║  7. Search books                 ║\n"
              << "  ║  8. Library summary              ║\n"
              << "  ║  0. Exit                         ║\n"
              << "  ╚══════════════════════════════════╝\n";
}

int main() {
    Library lib("City Central Library");
    lib.seedData();

    std::cout << "\n  Welcome to the Library Management System!\n"
              << "  (Sample books and members have been pre-loaded.)\n";

    int choice = -1;
    while (choice != 0) {
        printMenu();
        choice = readInt("  Select an option: ");

        switch (choice) {
            case 1:
                lib.listBooks();
                break;

            case 2:
                lib.listMembers();
                break;

            case 3: {
                std::string title  = readLine("  Title  : ");
                std::string author = readLine("  Author : ");
                int         year   = readYear("  Year   : ");
                lib.addBook(title, author, year);
                break;
            }

            case 4: {
                std::string name  = readLine("  Name  : ");
                std::string email = readLine("  Email : ");
                lib.addMember(name, email);
                break;
            }

            case 5: {
                int memberId = readInt("  Member ID : ");
                int bookId   = readInt("  Book ID   : ");
                lib.checkOutBook(memberId, bookId);
                break;
            }

            case 6: {
                int memberId = readInt("  Member ID : ");
                int bookId   = readInt("  Book ID   : ");
                lib.returnBook(memberId, bookId);
                break;
            }

            case 7: {
                std::string query = readLine("  Search (title/author): ");
                lib.searchBooks(query);
                break;
            }

            case 8:
                lib.summary();
                break;

            case 0:
                std::cout << "\n  Goodbye! Have a great day.\n\n";
                break;

            default:
                std::cout << "  ⚠  Unknown option. Choose 0–8.\n";
        }
    }

    return 0;
}
