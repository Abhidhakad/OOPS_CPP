#include <iostream>
#include <vector>

using namespace std;

class Book {
public:
    int bookId;
    string title;
    string author;
    bool availability;

    Book(int bookId, string title, string author, bool availability) {
        this->bookId = bookId;
        this->title = title;
        this->author = author;
        this->availability = availability;
    }

    void display() {
        cout << "Book ID: " << bookId << endl;
        cout << "Book Name: " << title << endl;
        cout << "Author Name: " << author << endl;
        cout << "Available: " << (availability ? "Yes" : "No") << endl;
        cout << "------------------------" << endl;
    }
};

class Member {
public:
    int memberID;
    string name;
    vector<int> borrowedBookIds; // store only book IDs

    Member(int id, string n) : memberID(id), name(n) {}

    void display() {
        cout << "MemberID: " << memberID << " | Name: " << name << endl;
        cout << "Borrowed Books IDs: ";
        if (borrowedBookIds.empty()) {
            cout << "None";
        } else {
            for (int id : borrowedBookIds) {
                cout << id << " ";
            }
        }
        cout << endl;
    }
};

class Library {
public:
    vector<Book> books;
    vector<Member> members;

    void addBook(Book book) {
        books.push_back(book);
    }

    void addMember(Member member) {
        members.push_back(member);
    }

    Book* findBookById(int id) {
        for (auto &book : books) {
            if (book.bookId == id) return &book;
        }
        return nullptr;
    }

    Member* findMemberById(int id) {
        for (auto &member : members) {
            if (member.memberID == id) return &member;
        }
        return nullptr;
    }

    void borrowBook(int memberID, int bookId) {
        Member* member = findMemberById(memberID);
        Book* book = findBookById(bookId);

        if (member && book && book->availability) {
            member->borrowedBookIds.push_back(bookId);
            book->availability = false;
            cout << "Book borrowed successfully!" << endl;
        } else {
            cout << "Book not available or member not found!" << endl;
        }
    }

    void returnBook(int memberID, int bookId) {
        Member* member = findMemberById(memberID);
        Book* book = findBookById(bookId);

        if (member && book) {
            auto it = find(member->borrowedBookIds.begin(), member->borrowedBookIds.end(), bookId);
            if (it != member->borrowedBookIds.end()) {
                member->borrowedBookIds.erase(it);
                book->availability = true;
                cout << "Book returned successfully." << endl;
            } else {
                cout << "This book was not borrowed by the member." << endl;
            }
        } else {
            cout << "Member or book not found." << endl;
        }
    }

    void displayAllBooks() {
        for (Book &book : books) {
            book.display();
        }
    }

    void displayAllMembers() {
        for (Member &member : members) {
            member.display();
        }
    }

    void displayBorrowedBooksOfMember(int memberID) {
        Member* member = findMemberById(memberID);
        if (!member) {
            cout << "Member not found!" << endl;
            return;
        }
        cout << "Borrowed books for " << member->name << ":" << endl;
        for (int id : member->borrowedBookIds) {
            Book* book = findBookById(id);
            if (book) book->display();
        }
    }
};

int main() {
    Library lib;

    lib.addBook(Book(1, "Intro to Programming", "Abhishek Nagar", true));
    lib.addBook(Book(2, "Learn JS with Abhi", "Abhishek Nagar", true));
    lib.addMember(Member(1, "Abhishek Nagar"));

    lib.borrowBook(1, 1);
    lib.displayBorrowedBooksOfMember(1);
    lib.displayAllBooks();

    lib.returnBook(1, 1);
    lib.displayAllBooks();

    return 0;
}
