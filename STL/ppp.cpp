#include<bits/stdc++.h>
using namespace std;

int main()
{
    int t;
    cin >> t;
    while(t--)
    {
        string batch;
        int key;
        string msg;
        cin >> batch >> key >> msg;

        int cng = ((-key) % 26);
        if (cng < 0)
        {
            cng = cng + 26;
        }

        for (int i = 0; i < msg.size(); i++)
        {
            char j = msg[i];

            if (j >= 'a' && j <= 'z')
            {
                j = 'a' + ((j - 'a' + cng) % 26);
            }
            else if (j >= 'A' && j <= 'Z')
            {
                j = 'A' + ((j - 'A' + cng) % 26);
            }

            msg[i] = j;
        }
        cout << msg << endl;
    }
    return 0;
}