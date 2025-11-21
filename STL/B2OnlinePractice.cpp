#include<bits/stdc++.h>
using namespace std;

map<int,string>book;
map<int , bool>bookAvaibility;
map<int,int>search_c;
map<int, bool> issued;
int bookToken = 100;

void AddBook(string title){
    book.insert({bookToken,title});
    bookAvaibility.insert({bookToken,true});
    issued.insert({bookToken, false});
    bookToken++;
}
void SearchBook(int bookId){
    if(book.find(bookId)==book.end()){
        cout << "Book was not available" << endl;
    }
    else{
        cout << "Book is available" << endl;
        cout << "ISBN" << bookId << " " << "Title: " << book[bookId] << endl;
        search_c[bookId]++;
    }
}

int SearchCount(int bookId){
    return search_c[bookId];
}

void RemoveBook(int bookId){
    if(bookAvaibility[bookId]==true && issued[bookId]==false){
        bookAvaibility[bookId]=false;
        book.erase(bookId);
        issued.erase(bookId);
        search_c.erase(bookId);
    }
    else{
         cout << "Cannot remove book. It may be issued or unavailable." << endl;
    }
}

void DisplayAllBook(){

    for(auto &i:book){
         if (bookAvaibility[i.first]) {
            cout << "ID: ISBN " << i.first << " Title: " << i.second << endl;
        }
    }
}

int main(){

    int n;
    string name;

    while(1){
        cout << "Choose operation(1-8): ";
        cin >> n;

        switch(n){

        case 1:
           cout << "Book title: ";
           cin.ignore();
           getline(cin,name);
           AddBook(name);
           break;

        case 2:
            cout << "Book Id: ";
            int bookId;
            cin >> bookId;
            SearchBook(bookId);
            break;
        case 3:
            cout << "Book Id: ";
           // int bookId;
            cin >> bookId;
            cout << "Search count: " << SearchCount(bookId) << endl;
            break;
        case 4:
            cout << "Book Id: ";
           // int bookId;
            cin >> bookId;
            RemoveBook(bookId);
            break;
        case 5:
            cout << "Showing all books: " << endl;
            DisplayAllBook();
            break;
        case 6:
            cout << "Book Id: ";
           // int bookId;
            cin >> bookId;
            IssueBook(bookId);
            break;

        case 7:
            cout << "Book Id: ";
           // int bookId;
            cin >> bookId;
            ReturnBook(bookId);
            break;

        case 8:
            cout << "Exiting the program" << endl;
            return 0;

        default:
            cout << "Invalid choice. Please choose a number between 1 and 8." << endl;

        }
    }

}
