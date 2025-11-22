#include <iostream>
#include <string>
using namespace std;

// ----------- Book Node -----------
struct Book {
    int bookID;
    string bookTitle;
    string authorName;
    string status; // "Available" or "Issued"
    Book* next;
};

// ----------- Linked List Class -----------
class BookList {
private:
    Book* head;
public:
    BookList() { head = nullptr; }

    void insertBook(int id, string title, string author) {
        Book* newBook = new Book{id, title, author, "Available", nullptr};
        if (!head) {
            head = newBook;
        } else {
            Book* temp = head;
            while (temp->next) temp = temp->next;
            temp->next = newBook;
        }
        cout << "✅ Book added successfully!\n";
    }

    void deleteBook(int id) {
        if (!head) { cout << "Library is empty.\n"; return; }
        Book* temp = head;
        Book* prev = nullptr;

        while (temp && temp->bookID != id) {
            prev = temp;
            temp = temp->next;
        }

        if (!temp) {
            cout << "❌ Book not found!\n";
            return;
        }

        if (!prev)
            head = temp->next;
        else
            prev->next = temp->next;

        delete temp;
        cout << "🗑️ Book deleted successfully!\n";
    }

    Book* searchBook(int id) {
        Book* temp = head;
        while (temp) {
            if (temp->bookID == id) return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    void displayBooks() {
        if (!head) {
            cout << "📚 No books in library.\n";
            return;
        }
        cout << "\n------ Current Library Books ------\n";
        Book* temp = head;
        while (temp) {
            cout << "ID: " << temp->bookID
                 << " | Title: " << temp->bookTitle
                 << " | Author: " << temp->authorName
                 << " | Status: " << temp->status << endl;
            temp = temp->next;
        }
        cout << "----------------------------------\n";
    }
};

// ----------- Stack for Transactions -----------
struct Transaction {
    int bookID;
    string action; // "ISSUE" or "RETURN"
    Transaction* next;
};

class TransactionStack {
private:
    Transaction* top;
public:
    TransactionStack() { top = nullptr; }

    void push(int id, string act) {
        Transaction* newT = new Transaction{id, act, top};
        top = newT;
    }

    bool isEmpty() { return top == nullptr; }

    Transaction pop() {
        if (isEmpty()) return {-1, "EMPTY", nullptr};
        Transaction* temp = top;
        top = top->next;
        Transaction popped = *temp;
        delete temp;
        return popped;
    }

    void viewTransactions() {
        if (!top) {
            cout << "No transactions yet.\n";
            return;
        }
        cout << "\n------ Recent Transactions ------\n";
        Transaction* temp = top;
        while (temp) {
            cout << "BookID: " << temp->bookID
                 << " | Action: " << temp->action << endl;
            temp = temp->next;
        }
        cout << "--------------------------------\n";
    }
};

// ----------- Transaction Manager -----------
class Library {
private:
    BookList books;
    TransactionStack stack;
public:
    void insertBook() {
        int id; string title, author;
        cout << "Enter Book ID: "; cin >> id;
        cin.ignore();
        cout << "Enter Book Title: "; getline(cin, title);
        cout << "Enter Author Name: "; getline(cin, author);
        books.insertBook(id, title, author);
    }

    void issueBook(int id) {
        Book* b = books.searchBook(id);
        if (!b) { cout << "❌ Book not found.\n"; return; }
        if (b->status == "Issued") { cout << "⚠️ Already issued.\n"; return; }
        b->status = "Issued";
        stack.push(id, "ISSUE");
        cout << "📕 Book issued successfully!\n";
    }

    void returnBook(int id) {
        Book* b = books.searchBook(id);
        if (!b) { cout << "❌ Book not found.\n"; return; }
        if (b->status == "Available") { cout << "⚠️ Already available.\n"; return; }
        b->status = "Available";
        stack.push(id, "RETURN");
        cout << "📗 Book returned successfully!\n";
    }

    void undoTransaction() {
        if (stack.isEmpty()) {
            cout << "No transaction to undo.\n";
            return;
        }
        Transaction last = stack.pop();
        Book* b = books.searchBook(last.bookID);
        if (!b) return;

        if (last.action == "ISSUE") {
            b->status = "Available";
            cout << "🔄 Undo: Book re-marked as Available.\n";
        } else if (last.action == "RETURN") {
            b->status = "Issued";
            cout << "🔄 Undo: Book re-marked as Issued.\n";
        }
    }

    void displayAll() { books.displayBooks(); }
    void showTransactions() { stack.viewTransactions(); }
};

// ----------- Main Function -----------
int main() {
    Library lib;
    int choice, id;

    do {
        cout << "\n===== Library Book Management System =====\n";
        cout << "1. Add Book\n2. Delete Book\n3. Issue Book\n4. Return Book\n";
        cout << "5. Undo Last Transaction\n6. Display Books\n7. View Transactions\n0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: lib.insertBook(); break;
            case 2:
                cout << "Enter Book ID to delete: "; cin >> id;
                lib.displayAll();
                lib.displayAll();
                break;
            case 3:
                cout << "Enter Book ID to issue: "; cin >> id;
                lib.issueBook(id); break;
            case 4:
                cout << "Enter Book ID to return: "; cin >> id;
                lib.returnBook(id); break;
            case 5:
                lib.undoTransaction(); break;
            case 6:
                lib.displayAll(); break;
            case 7:
                lib.showTransactions(); break;
            case 0:
                cout << "Exiting system...\n"; break;
            default:
                cout << "Invalid choice!\n";
        }
    } while(choice != 0);

    return 0;
}
