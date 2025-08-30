#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Book 
{
public:
    int id;
    string title;
    string author;
    int quantity;

    void inputBook()// take book details from user
    { 
        cout << "Enter Book ID: ";
        cin >> id;
        cin.ignore(); // ignore extra enter key
        cout << "Enter Title: ";
        getline(cin, title);
        cout << "Enter Author: ";
        getline(cin, author);
        cout << "Enter Quantity: ";
        cin >> quantity;
    }

    void displayBook()// print book details
    { 
       cout << "ID: " << id << endl;
       cout << "Title: " << title << endl;
       cout << "Author: " << author << endl;
       cout << "Quantity: " << quantity << endl;
    }
};

const int MAX = 100; // max books limit
Book books[MAX];
int bookCount = 0; // current total books

void saveToFile()
{ // save all books to file
    ofstream file("library.txt"); // open file in write mode
    file << bookCount << endl; // total books
    for (int i = 0; i < bookCount; i++) {
        // write each book one by one
        file << books[i].id << endl;
        file << books[i].title << endl;
        file << books[i].author << endl;
        file << books[i].quantity << endl;
    }
    file.close(); // close file
}

void loadFromFile() // load books from file
{ 
    ifstream file("library.txt"); // open file in read mode
    if (!file) return; // if no file then return
    file >> bookCount; // read total books
    file.ignore();
    for (int i = 0; i < bookCount; i++)
    {
        // read each book one by one
        file >> books[i].id;
        file.ignore();
        getline(file, books[i].title);
        getline(file, books[i].author);
        file >> books[i].quantity;
        file.ignore();
    }
    file.close(); // close file
}

void addBook() // add new book
{
    if (bookCount >= MAX)  // check limit
    {
        cout << "Library full!" << endl;
        return;
    }
    books[bookCount].inputBook(); // take input
    bookCount++; // increase count
    cout << "Book added!" << endl;
}

void viewBooks() // display all books
{
    if (bookCount == 0) // if no book available
    {
        cout << "No books." << endl;
        return;
    }
    for (int i = 0; i < bookCount; i++) 
    {
        books[i].displayBook(); // show each book
    }
}

void borrowBook()  // borrow a book
{
    int id;
    cout << "Enter Book ID: ";
    cin >> id;
    for (int i = 0; i < bookCount; i++) 
    {
        if (books[i].id == id) { // check if ID matches
            if (books[i].quantity > 0) // check availability
            { 
                books[i].quantity--; // reduce quantity
                cout << "You borrowed: " << books[i].title << endl;
            }
            else {
                cout << "Not available!" << endl;
            }
            return;
        }
    }
    cout << "Book not found!" << endl;
}

void returnBook()  // return a book
{
    int id;
    cout << "Enter Book ID: ";
    cin >> id;
    for (int i = 0; i < bookCount; i++) 
    {
        if (books[i].id == id)  // check ID
        {
            books[i].quantity++; // increase quantity
            cout << "Returned" << endl;
            return;
        }
    }
    cout << "Book not found" << endl;
}

int main() {
    loadFromFile(); // load data at start
    int choice;
    do {
        // main menu
        cout << "\n===== Library System =====" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. View Books" << endl;
        cout << "3. Borrow Book" << endl;
        cout << "4. Return Book" << endl;
        cout << "5. Save & Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;

        // menu working
        switch (choice) {
        case 1: addBook(); break;
        case 2: viewBooks(); break;
        case 3: borrowBook(); break;
        case 4: returnBook(); break;
        case 5: saveToFile(); cout << "Data saved!" << endl; break;
        default: cout << "Invalid choice!" << endl;
        }
    } while (choice != 5); // loop until exit

    return 0;
}
