#include<bits/stdc++.h>
using namespace std;
void frequency_sort(vector<int> &v,int k)
{
    map<int,int> mp1;
     priority_queue<pair<int,int>> pq;

    vector<int> temp=v;
    for(int i=0;i<temp.size();i++)
    {
         int c=1;
         int x=temp[i];
        for(int j=0;j<temp.size();j++)
        {

            if(i!=j)
            {
                if(temp[i]==temp[j])
                {
                c++;
                }
            }
        }
        if(c>k)
        mp1.insert({x,c});
    }
    for(map<int,int>::iterator i=mp1.begin();i!=mp1.end();i++)
    {
      pq.push({i->second,i->first});
    }
 while (!pq.empty()) {
        cout<<pq.top().second<<" Frequency: "<< pq.top().first<<endl;

        pq.pop();
    }
    cout << endl;


}
int main()
{
      vector<int> v={3,6,4,3,2,5,5,7,7,8,1,2,2,2,2,2,3};

      frequency_sort(v,2);
}


