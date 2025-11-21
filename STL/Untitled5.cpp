#include<bits/stdc++.h>
using namespace std;

struct Comparator {
    bool operator()(pair<int,pair<double ,string>>* a, pair<int,pair<double,string>>* b) {
        return a->second.first < b->second.first; // Sorting by the 'double' value in descending order
    }
};

int main() {
    pair<int, pair<double,string>>* p1 = make_pair(50, make_pair(412.12, "ABC"));
    pair<int, pair<double,string>>* p2 = make_pair(50, make_pair(121.12, "DEF"));
    pair<int, pair<double,string>>* p3 = make_pair(25, make_pair(5.55, "GHI"));
    priority_queue<pair<int,pair<double,string>>*, vector<pair<int,pair<double,string>>*>, Comparator> pq;

    pq.push(p1);
    pq.push(p2);
    pq.push(p3);

    // Fixing the invalid line p1.first == 3333;
    p1->first = 1000; // Proper assignment, if needed

    // Printing the priority queue contents, sorted by the 'double' value
    while(!pq.empty()) {
        pair<int,pair<double,string>>* p = pq.top();
        cout << p->first << " " << p->second.first << " " << p->second.second << endl;
        pq.pop();
    }

    return 0;
}

