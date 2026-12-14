
#include <iostream>
#include <fstream>
#include <vector>
using namespace std;
class Member {
public:
    string name;

    Member(string n) {
        name = n;
    }
};

class Student : public Member {
public:
    int id;
    Student(string n, int i) : Member(n) {
        id = i;
    }
};

class Book {
public:
    int id;
    string title;
    string author;
    bool available;

    Book(int i, string t, string a) {
        id = i;
        title = t;
        author = a;
        available = true;
    }
};

class Library {
private:
    vector<Book> books;

public:
    void addBook() {
        int id;
        string title, author;

        cout << "Enter Book ID: ";
        cin >> id;

        for (auto &b : books) {
            if (b.id == id) {
                cout << "Book ID already exists!\n";
                return;
            }
        }

        cin.ignore();

        cout << "Enter Book Name: ";
        getline(cin, title);

        cout << "Enter Author: ";
        getline(cin, author);

        books.emplace_back(id, title, author);

        ofstream file("books.txt", ios::app);
        file << id << " " << title << " " << author << endl;
        file.close();

        cout << "Book Added Successfully!\n";
    }

    // Display Books
    void displayBooks() {
        if (books.empty()) {
            cout << "No Books Available!\n";
            return;
        }

        for (auto &b : books) {
            cout << "\nBook ID: " << b.id;
            cout << "\nTitle: " << b.title;
            cout << "\nAuthor: " << b.author;
            cout << "\nStatus: "
                 << (b.available ? "Available" : "Issued");
            cout << "\n-------------------\n";
        }
    }

    // Search Book
    void searchBook() {
        int id;
        cout << "Enter Book ID: ";
        cin >> id;

        for (auto &b : books) {
            if (b.id == id) {
                cout << "Book Found!\n";
                cout << "Title: " << b.title << endl;
                cout << "Author: " << b.author << endl;
                return;
            }
        }

        cout << "Book Not Found!\n";
    }

    // Issue Book
    void issueBook() {
        int id, studentID;
        string name;

        cout << "Enter Book ID: ";
        cin >> id;

        for (auto &b : books) {
            if (b.id == id) {
                if (!b.available) {
                    cout << "Book Already Issued!\n";
                    return;
                }

                cout << "Enter Student ID: ";
                cin >> studentID;

                cin.ignore();
                cout << "Enter Student Name: ";
                getline(cin, name);

                Student s(name, studentID);

                b.available = false;

                cout << "Book Issued to "
                     << s.name << " Successfully!\n";
                return;
            }
        }

        cout << "Book Not Found!\n";
    }

    // Return Book and Calculate Fine
    void returnBook() {
        int id, days;

        cout << "Enter Book ID: ";
        cin >> id;

        for (auto &b : books) {
            if (b.id == id) {
                if (b.available) {
                    cout << "Book Was Not Issued!\n";
                    return;
                }

                cout << "Enter Late Days: ";
                cin >> days;

                if (days < 0) {
                    cout << "Invalid Days!\n";
                    return;
                }

                int fine = days * 5;

                b.available = true;

                cout << "Book Returned Successfully!\n";
                cout << "Total Fine: Rs. " << fine << endl;
                return;
            }
        }

        cout << "Book Not Found!\n";
    }
};

int main() {
    Library l;
    int choice;

    do {
        cout << "\n===== LIBRARY MANAGEMENT =====\n";
        cout << "1. Add Book\n";
        cout << "2. Display Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";

        cout << "Enter Choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                l.addBook();
                break;

            case 2:
                l.displayBooks();
                break;

            case 3:
                l.searchBook();
                break;

            case 4:
                l.issueBook();
                break;

            case 5:
                l.returnBook();
                break;

            case 6:
                cout << "Thank You! Visit Again!\n";
                break;

            default:
                cout << "Invalid Choice!\n";
        }

    } while (choice != 6);

    return 0;
}
