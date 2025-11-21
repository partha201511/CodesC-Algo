#include<bits/stdc++.h>
using namespace std;

map<int,pair<string,int>> movie;

void addMovie(){
    int id,copies;
    string title;

    cout << "Movie Name: ";
    cin.ignore();
    getline(cin,title);

    cout << "Movie's ID: ";
    cin >> id;

    cout << "Movie's Copies: ";
    cin >> copies;

    auto it = movie.find(id);
    if(it!=movie.end()){
        cout << "Movie is already added!" << endl;
    }
    else{
        movie[id]={title,copies};
        cout << "Movie is added" << endl;
    }
}
void removeMovie(){
    int id;
    cout << "Enter ID to remove a Movie: ";
    cin >> id;

    auto it = movie.find(id);
    if(it==movie.end()){
        cout << "Movie is not in the list!" << endl;
    }
    else{
       // movie.erase(title);
        movie.erase(id);
       // movie.erase(copies);
        cout << "Movie is removed!" << endl;
    }

}

void printAllMovie(){
    for(auto it = movie.begin();it!=movie.end();it++){
        cout << "Movie Title: " << it->second.first << ", ID: " << it->first << ", Copies: "<< it->second.second << endl;
    }
}

void rentMovie(){
    int id;
    cout << "Enter Movie ID to rent: ";
    cin >> id;
    auto it = movie.find(id);
    if(it==movie.end()){
        cout << "Movie is not in the list!" << endl;
    }
    else{
        it->second.second -= 1;
        cout << it->second.first << "is purchased and remaining copies are " << it->second.second << endl;
    }

}

void returnMovie(){
    int id;
    cout << "Enter Movie ID to return: ";
    cin >> id;

    auto it = movie.find(id);
    if(it==movie.end()){
        cout << "The id number of movie is wrong!" << endl;
    }
    else{
        it->second.second += 1;
        cout << it->second.first << " is retunned and remaining copies are " << it->second.second << endl;
    }

}
int main(){

    int choice;
    while(1){
        cout << "Choose Operation(1-6): ";
        cin >> choice;

        switch(choice){

        case 1:
            addMovie();
            break;

        case 2:
            removeMovie();
            break;

        case 3:
            printAllMovie();
            break;

        case 4:
            rentMovie();
            break;

        case 5:
            returnMovie();
            break;

        case 6:
            cout << "Exiting the program!" << endl;
            return 0;

        default:
            cout << "Error Operation! Choose Operation(1-6): " << endl;
        }
    }
}
