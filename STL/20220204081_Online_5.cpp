#include<bits/stdc++.h>
using namespace std;

map<int,string> book;
map<int,bool> bookAvaibility;
string bookName;
int bookToken=100;
vector<int> search_c;
map<int,bool>issued;
void addBook(string title)
{

    book.insert({bookToken,title});
    bookAvaibility.insert({bookToken,true});
    issued.insert({bookToken,false});
    bookToken++;

}
void searchBook(int bookID)
{

    if(book.find(bookID)==book.end())
    {
        cout<<"Book not available"<<endl;
    }
    else
    {
        cout<<"Book available"<<endl;
        string id=to_string(bookID);
        cout<<"ID :"<<"ISBN"<<id<<" ";
        cout<<"Title: "<<book[bookID]<<endl;
        search_c[bookID]++;
    }


}
int displaySearch_c(int bookID)
{
    return search_c[bookID];
}
void removeBook(int bookID)
{
    if(bookAvaibility[bookID]==true&&issued[bookID]==false)
    {
        bookAvaibility[bookID]=false;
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
    if(bookAvaibility[bookID]==true)
    {
        if(issued[bookID]==false)
            issued.insert({bookID,true});
        else
        {
            cout<<"Book already issued";
            return;
        }
    }
    else
    {
        cout<<"Book not available";
        return;
    }

}
void returnBook(int bookID)
{
    if(bookAvaibility[bookID]==false)
        bookAvaibility[bookID]=true;
}





int main()
{
    string name;

    int choice;


    while(1)
    {
        cout<<"Choose operation(1-8): ";
        cin>>choice;
        if(choice==1)
        {
            cin>>name;
            addBook(name);
        }
        if(choice==2)
        {
            int bkID;
            cin>>bkID;
            searchBook(bkID);
        }
        if(choice==3)
        {
            int bkID;
            cin>>bkID;
            cout<<displaySearch_c(bkID);
            // cout<<"Book Available"<<endl;
            //else
            //cout<<"Not available"<<endl;
        }
        if(choice==4)
        {
            int bkID;
            cin>>bkID;
            removeBook(bkID);
        }
        if(choice==5)
        {
            displayAllBooks();
        }
        if(choice==6)
        {
            int bkID;
            cin>>bkID;
            issueBook(bkID);
        }
        if(choice==7)
        {
            int bkID;
            cin>>bkID;
            returnBook(bkID);
        }
        if(choice==8)
        {
            break;
        }
    }
}

