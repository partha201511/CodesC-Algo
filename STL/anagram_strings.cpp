#include<bits/stdc++.h>
using namespace std;
bool anagram(string s1,string s2)
{
    if(s1.length()!=s2.length())
        return false;

    sort(s1.begin(),s1.end());
    sort(s2.begin(),s2.end());

    for(int i=0; i<s1.length(); i++)
    {
        if(!tolower(s1[i])==tolower(s2[i]))
            return false;
    }
    return true;

}
int main()
{
    string a="Triangle",b="integral";

    if(anagram(a,b))
        cout<<"Strings are Anagram";
    else
        cout<<"Not Anagram";
}
