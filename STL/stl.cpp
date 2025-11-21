#include<bits/stdc++.h>
using namespace std;

int main()
{
    //PAIR

   /*
    vector<pair <int,string>> pair1(5);

    for(int i=0; i<pair1.size(); i++)
    {
        int x;
        string y;
        cout<<"Enter ID: ";
        cin>>x;
        cout<<"Enter Name: ";
        cin>>y;
       pair1[i]={x, y};
    }

    //pair1[3]=make_pair(81,"Sadeed");
   // pair1[4] = {80, "Faiad"};


    for(int i=0; i<5; i++)
    {
        cout<<  pair1[i].first<<" , ";
        cout<<  pair1[i].second<<endl;
    }
*/

    //Priority Queue
/*    vector<int> v={5,2,4,10,6,9,8};

    priority_queue<int> pq;
    cout<<"Vector: ";
    for(int i=0;i<v.size();i++)
    {
       pq.push(v[i]);
       cout<<v[i]<<" ";
    }
    cout<<endl;

    cout<<"Priority Queue: ";

    while(!pq.empty())
    {
        cout<<pq.top()<<" ";
        pq.pop();
    }
*/
    //MAP
/*     map<string,int> mp;
     map<int,string> mp1;
     mp["chudi"]=2;
     mp["mayre"]=3;
     mp["Tor"]=1;

     mp.erase("mayre");

     for(map<string,int>::iterator i=mp.begin();i!=mp.end();i++)
     {
         cout<<i->second<<" ";
     }

     for(int i=0;i<3;i++)
     {
         int x;
         string y;
         cout<<"Key: ";
         cin>>x;
         cout<<"Element: ";
         cin>>y;
         mp1.insert(pair<int,string>(x,y));

     }
     for(map<int,string>::iterator i=mp1.begin();i!=mp1.end();i++)
     {
         cout<<i->second<<" ";
     }
*/

     //List

/*     list<int> lst{12,15,11,10,19,13};

     for (auto i : lst) {
        cout << i << ' ';
    }
    cout<<endl;

     lst.push_front(14);
     lst.push_back(16);

       for (auto i : lst) {
        cout << i << ' ';
    }
    cout<<endl;

    lst.sort();

       for (auto i : lst) {
        cout << i << ' ';
    }
    cout<<endl;

    lst.reverse();

       for (auto i : lst) {
        cout << i << ' ';
    }
    cout<<endl;

    lst.pop_front();

       for (auto i : lst) {
        cout << i << ' ';
    }
    cout<<endl; */

    //Set
/*
   //set<int> st; //normal set

  // set<int,greater<int>> st; //descending set
    st.insert(4);
    st.insert(2);
    st.insert(5);
      st.insert(4);
    st.insert(2);
      st.insert(3);
    st.insert(1);

    for(auto& i:st)
        cout<<i<<endl;
  cout<<"Upper Bound of 2: ";
  cout<<*st.upper_bound(2)<<endl;
   cout<<"Lower Bound of 2: ";
  cout<<*st.lower_bound(2);
*/
}
