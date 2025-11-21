#include<bits/stdc++.h>
using namespace std;
//5 2 4 6 1 3

int binary(int arr[],int temp,int low,int high )


{

while(low<=high)
{

int mid=(high+low)/2;


if(arr[mid]==temp)
{

    return mid+1;
}
else if(arr[mid]<temp)
{
low=mid+1;

}
else{

    high=mid-1;
}


}

return low;
}
void insertionBinary(int arr[],int n)

{

for(int i=1;i<n;i++)
{
int temp=arr[i];

int loc=binary(arr,temp,0,i-1);
int j=i-1;
while(j>=loc)
{

    arr[j+1]=arr[j];
    j--;//5 5 4 6 1 3
}

arr [loc]=temp;//2 5 4 6 1 3
}


}
void print(int arr[],int n)
{
for(int i=0;i<n;i++)
{
    cout<<arr[i]<<" ";


}
cout << endl;
}
int main() {
   int n;
cout<<"enter size:"<<endl;
cin>>n;
int arr[n];
cout<<"entr array:"<<endl;
for(int i=0;i<n;i++)
{
    cin>>arr[i];

}
    cout << "Before sorting: ";
    print(arr, n);

    insertionBinary(arr, n);

    cout << "After sorting: ";
    print(arr, n);

    return 0;
}