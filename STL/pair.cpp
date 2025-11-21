#include<bits/stdc++.h>
using namespace std;

int main() {

    cout << "hlw" << endl;

    pair<int, string> p1(1, "Apple");
    pair<int, string> p2;
    auto p3 = make_pair(3, "Banana");

    //pair<int,string> p3 =make_pair(3,"Banana");
    p2.first = 100;
    p2.second = "AUST";

    cout << "First: " << p1.first << " Second: " << p1.second << endl;

    // Modify p1
    p1.first = 55;
    p1.second = "Something";

    cout << "First: " << p1.first << " Second: " << p1.second << endl;

    cout << "first: " << p2.first << " second: " << p2.second << endl;
    cout << "first: " << p3.first << " second: " << p3.second << endl;


    pair<int, pair<double, string>> p4 = make_pair(50, make_pair(1.11, "Aust"));

    cout << "first: " << p4.first
         << " second: " << p4.second.first
         << " " << p4.second.second << endl;



    return 0;
}

