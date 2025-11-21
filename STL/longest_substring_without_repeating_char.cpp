#include<bits/stdc++.h>
using namespace std;
struct Compare
{
    bool operator()(const string &a, const string &b)
    {
        return a.size() < b.size();
    }
};
void longest_substr(string s)
{

    priority_queue<string, vector<string>, Compare> pq;

    for(int i=0; i<s.length(); i++)
    {
        string sub_s="";
        sub_s+=s[i];
        for(int j=i+1; j<s.length(); j++)
        {
             if(sub_s.find(s[j]) != string::npos)
                break;
            sub_s+=s[j];


        }
        pq.push(sub_s);
    }

    cout<<pq.top();
}
int main()
{
    string s1="subsandwich";

    longest_substr(s1);
}
