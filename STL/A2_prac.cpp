#include<bits/stdc++.h>
using namespace std;
map<int,pair<string,double>>student;

void addInfo(){
    int roll;
    double cg;

    cout << "Name: ";
    string name;
    cin.ignore();
    getline(cin,name);

    cout << "Roll: ";
    cin >> roll;

    cout << "CGPA: ";
    cin >> cg;

    auto it=student.find(roll);
    if(it!=student.end()){
        cout << "That information is already here!";
    }
    else{
        student[roll] = {name,cg};
        cout << "Information Stored";
    }
}

void searchId(){
    int roll;

    cout << "Enter roll to search: ";
    cin >> roll;

    auto it=student.find(roll);
    if(it==student.end()){
        cout << "Information is not found!";
    }
    else{
        cout << "Student Name: " << it->second.first << ", Roll: " << it->first << ", CGPA: " << it->second.second << endl;
    }

}

void printInfo(){
    for(auto it=student.rbegin();it!=student.rend();it++){
        cout << "Student Name: " << it->second.first << ", Roll: " << it->first << ", CGPA: " << it->second.second << endl;
    }

}
int main(){
    int choice;

    while(1){

        cout << "Choose Operation (1-4): ";
        cin >> choice;

        switch(choice){

        case 1:
            addInfo();
            break;

        case 2:
            searchId();
            break;

        case 3:
            printInfo();
            break;

        case 4:
            cout << "Exiting the program" << endl;
            return 0;

        default:
            cout << "Error Operation!Choose Operation (1-4)" << endl;
        }
    }

}
