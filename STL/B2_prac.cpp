#include<bits/stdc++.h>
using namespace std;

map<int,string>book;
int bookToken = 100;

map<int,bool>availability ;
map<int,bool>issue;
map<int,int>search_count;

void addBook(){

    string title;
    cout << "Enter title: " ;
    cin >> title;

    book.insert({bookToken,title});
    availability.insert({bookToken,true});
    issue.insert({bookToken,false});
    search_count.insert({bookToken,0});
    bookToken++;

}

void searchBook(){

    int id;
    cout << "Enter Book ID to search it: ";
    cin >> id;

    if(availability[id]==true){
        cout << "Book is available" << endl;
        cout << "ID: ISBN" <<id <<", Title: " <<book[id] << endl;
        search_count[id]++;

    }
    else{
        cout << "Book is not available" << endl;
    }

}
void searchCount(){
    int id;
    cout << "Enter book id that total search count: ";
    cin >> id;

    cout << "Search Count: " << search_count[id];
}

void removeBook(){

    int id;
    cout << "Enter book id to remove: ";
    cin >> id;

    if(availability[id]== true && issue[id]==false){
        book.erase(id);
        availability[id]=false;
    }
    else{
        cout << "Book not are in the list" << endl;
    }
}

void displayAllBook(){
    for(auto it=book.begin();it!=book.end();it++){
        cout << "ID: ISBN" <<it->first <<", Title: " <<it->second << endl;
    }
}

void issueBook(){
    int id;
    cout << "Enter book id to issue: ";
    cin >> id;

    if(availability[id]== true && issue[id]==false){
        issue[id] = true;
        cout << "Book issued successfully" << endl;
    }
    else{
        cout << "Book already issued" << endl;
    }

}

void returnBook(){
    int id;
    cout << "Enter book id to return: ";
    cin >> id;

    if(availability[id]== true && issue[id]==true){
        issue[id] = false;
        cout << "Book return successfully" << endl;
    }
    else{
        cout << "Book already returned" << endl;
    }

}



int main(){
    int choice;

    while(1){

        cout << "Choose Operation(1-8): ";
        cin >> choice;

        switch(choice){

            case 1:
                addBook();
                break;
            case 2:
                searchBook();
                break;
            case 3:
                searchCount();
                break;
            case 4:
                removeBook();
                break;
            case 5:
                displayAllBook();
                break;
            case 6:
                issueBook();
                break;
            case 7:
                returnBook();
                break;
            case 8:
                cout << "Exit the program!" << endl;
                return 0;
            default:
                cout << "Error Operation!Choose Operation(1-8):";

        }
    }
}
