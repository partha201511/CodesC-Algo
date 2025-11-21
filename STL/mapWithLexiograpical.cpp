#include<bits/stdc++.h>
using namespace std;
int main(){

    map<string,int>m;
    int n;
    string s;
    cin >> n;
    for(int i=0;i<n;i++){
        cin >> s;
        m[s]++;
    }
    for(auto &pr:m){
        cout << pr.first << " " << pr.second << " " << endl;
    }
}
