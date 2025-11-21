#include<bits/stdc++.h>
using namespace std;
void merging(int A[],int B[],int C[],int m,int n)

{
   int i=0,j=0,p=0;
   while(i<m && j<n)
   {
         if(A[i]<B[j])
         {
           C[p++]=A[i++];

         }
         else{
         C[p++]=B[j++];
         }
        }
        for(;i<m;i++)//int i=0 kora mane abar notun kore i er value set kor dilam tai 0 theke looping suru ..kintu ekhane caiteci je exiting i er value...mane jtotuku kaj hoise tar por diya suru..abar suru thke suru na
        {
            C[p++]=A[i++];
        }
           for(;j<n;j++)
        {
            C[p++]=B[j++];
        }
       

}
    

void print(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
}
int main()
{

int m,n;
//cout<<"enter size:"<<endl;
cout << "Enter size of first array: ";
cin>>m;
cout << "Enter size of scond array: ";
cin>>n;
int A[m],B[n];
cout<<"entr array1:"<<endl;
for(int i=0;i<m;i++)
{
    cin>>A[i];

}
cout<<"entr array2:"<<endl;
for(int i=0;i<n;i++)
{
    cin>>B[i];

}
int C[m+n];//ei line parinai
cout<<"Before merging"<<endl;
cout<<" array1:"<<endl;
print( A, m);
cout<<"entr array2:"<<endl;
print( B, n);
merging(A,B,C,m,n);
cout<<"after merging"<<endl;
print( C, m+n);
}