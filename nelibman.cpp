#include <iostream>
#include <fstream>
#include <string>
using namespace std;
 
// ── Person (Base Class) ──────────────────
class Person {
public:
    string name;
 
    void setName(string n) {
        name = n;
    }
};
 
// ── Book Class ────────────────────────────
class Book {
public:
    string title;
    string author;
    string status;
 
    void setBook(string t, string a) {
        title  = t;
        author = a;
        status = "ISSUED";
    }
};
 
// ── Student (Derived Class) ───────────────
class Student : public Person {
public:
    Book books[100];
    int  bookCount;
 
    Student() {
        bookCount = 0;
    }
 
    void issueBook() {
        string t, a;
        cout << "Enter book title  : ";
        cin >> ws;
        getline(cin, t);
        cout << "Enter book author : ";
        getline(cin, a);
 
        books[bookCount].setBook(t, a);
        bookCount++;
 
        cout << "[ISSUED] \"" << t << "\" added to your list!" << endl;
    }
 
    void returnBook() {
        if (bookCount == 0) { cout << "You have no issued books." << endl; return; }
 
        showBooks();
        cout << "Enter book number to return: ";
        int choice;
        cin >> choice;
        choice--;
 
        if (choice < 0 || choice >= bookCount) { cout << "Invalid number." << endl; return; }
        if (books[choice].status == "RETURNED") { cout << "Book already returned." << endl; return; }
 
        books[choice].status = "RETURNED";
        cout << "[RETURNED] \"" << books[choice].title << "\" marked as returned." << endl;
    }
 
    void showBooks() {
        if (bookCount == 0) { cout << "No books issued yet." << endl; return; }
 
        cout << "\n--- Issued Books for " << name << " ---" << endl;
        for (int i = 0; i < bookCount; i++) {
            cout << i + 1 << ". "
                 << "Title: "   << books[i].title  << " | "
                 << "Author: "  << books[i].author << " | "
                 << "Status: [" << books[i].status << "]"
                 << endl;
        }
        cout << "Total books: " << bookCount << endl;
    }
 
    // ── File Handling: save on exit ───────
    void saveToFile() {
        if (bookCount == 0) return;   // nothing to save
 
        string filename = name + ".txt";
        ofstream file(filename);
        if (!file) { cout << "Error saving file." << endl; return; }
 
        file << "--- Issued Books for " << name << " ---\n";
        for (int i = 0; i < bookCount; i++) {
            file << i + 1 << ". "
                 << "Title: "   << books[i].title  << " | "
                 << "Author: "  << books[i].author << " | "
                 << "Status: [" << books[i].status << "]\n";
        }
        file << "Total books: " << bookCount << "\n";
        file.close();
 
        cout << "Book list saved to: " << filename << endl;
    }
};
 
// ── Main ──────────────────────────────────
int main() {
    Student student;
    string n;
    int choice;
 
    cout << "=== Library Management System ===" << endl;
    cout << "Enter your name: ";
    cin >> ws;
    getline(cin, n);
    student.setName(n);
    cout << "Welcome, " << n << "!" << endl;
 
    do {
        cout << "\n=== Menu ===" << endl;
        cout << "1. Issue Book"     << endl;
        cout << "2. Return Book"    << endl;
        cout << "3. Show All Books" << endl;
        cout << "0. Exit"           << endl;
        cout << "Choice: ";
        cin >> choice;
 
        if      (choice == 1) student.issueBook();
        else if (choice == 2) student.returnBook();
        else if (choice == 3) student.showBooks();
        else if (choice != 0) cout << "Invalid choice." << endl;
 
    } while (choice != 0);
 
    // save book list to file before exit
    student.saveToFile();
 
    cout << "Goodbye, " << student.name << "!" << endl;
    return 0;
}
 