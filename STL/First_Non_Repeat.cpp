#include<bits/stdc++.h>
using namespace std;
void non_repeat(string s)
{
    pair<int,char> mp1;

    for(int i=0;i<s.length();i++)
    {
        int c=0;
        for(int j=0;j<s.length();j++)
        {
            if(i!=j)
            {
                if(s[i]==s[j])
                    c++;
            }
        }
        mp1={c,s[i]};
        if(mp1.first==0)
            break;

    }
    cout<<mp1.second;
}
int main()
{
    string s1="AAoBoBFEF";

    non_repeat(s1);


}
