#include<bits/stdc++.h>
using namespace std;

map<int, string> book;
map<int, bool> bookAvaibility;
map<int, bool> issued;
map<int, int> search_c; // To track search counts
int bookToken = 100;

void addBook(string title)
{
    book.insert({bookToken, title});
    bookAvaibility.insert({bookToken, true});
    issued.insert({bookToken, false});
    bookToken++;
}

void searchBook(int bookID)
{
    if (book.find(bookID) == book.end())
    {
        cout << "Book not available" << endl;
    }
    else
    {
        cout << "Book available" << endl;
        cout << "ID: ISBN" << bookID << " Title: " << book[bookID] << endl;
        search_c[bookID]++;
    }
}

int displaySearch_c(int bookID)
{
    return search_c[bookID];
}

void removeBook(int bookID)
{
    if (bookAvaibility[bookID] == true && issued[bookID] == false)
    {
        bookAvaibility[bookID] = false;
        book.erase(bookID);
        issued.erase(bookID);
        search_c.erase(bookID);
    }
    else
    {
        cout << "Cannot remove book. It may be issued or unavailable." << endl;
    }
}

void displayAllBooks() {
    for (auto i : book) {
        if (bookAvaibility[i.first]) {
            cout << "ID: ISBN " << i.first << " Title: " << i.second << endl;
        }
    }
}

void issueBook(int bookID)
{
    if (bookAvaibility[bookID] == true)
    {
        if (issued[bookID] == false)
        {
            issued[bookID] = true;
            cout << "Book issued successfully" << endl;
        }
        else
        {
            cout << "Book already issued" << endl;
        }
    }
    else
    {
        cout << "Book not available" << endl;
    }
}

void returnBook(int bookID)
{
    if (bookAvaibility[bookID] == false)
    {
        bookAvaibility[bookID] = true;
        issued[bookID] = false;  // Book is returned, set issued to false
        cout << "Book returned successfully" << endl;
    }
    else
    {
        cout << "Book is already available" << endl;
    }
}

int main()
{
    string name;
    int choice;

    while (1)
    {
        cout << "Choose operation (1-8): ";
        cin >> choice;
        switch (choice)
        {
        case 1:
            cout << "Enter book title: ";
            cin.ignore(); // to ignore the newline character left by the previous input
            getline(cin, name);
            addBook(name);
            break;
        case 2:
        {
            int bkID;
            cout << "Enter book ID: ";
            cin >> bkID;
            searchBook(bkID);
        }
        break;
        case 3:
        {
            int bkID;
            cout << "Enter book ID: ";
            cin >> bkID;
            cout << "Search count: " << displaySearch_c(bkID) << endl;
        }
        break;
        case 4:
        {
            int bkID;
            cout << "Enter book ID: ";
            cin >> bkID;
            removeBook(bkID);
        }
        break;
        case 5:
            displayAllBooks();
            break;
        case 6:
        {
            int bkID;
            cout << "Enter book ID: ";
            cin >> bkID;
            issueBook(bkID);
        }
        break;
        case 7:
        {
            int bkID;
            cout << "Enter book ID: ";
            cin >> bkID;
            returnBook(bkID);
        }
        break;
        case 8:
            cout << "Exiting the program." << endl;
            return 0;
        default:
            cout << "Invalid choice. Please choose a number between 1 and 8." << endl;
        }
    }
}

