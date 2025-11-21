#include<bits/stdc++.h>
using namespace std;


int binary(int arr[],int n,int key)

{
int s=0,e=n-1;
while(s<=e){
int mid=s + (e - s) / 2;


if(arr[mid]==key)
{

    return mid;
}

else if(arr[mid]<key)
{
 s=mid+1;


}
else{


     e=mid-1;
}
}
return -1;

}
int main()
{

int n;
cout<<"enter size:"<<endl;
cin>>n;
int arr[n];
cout<<"entr array:"<<endl;
for(int i=0;i<n;i++)
{
    cin>>arr[i];

}
int key;
cout<<"enter key:"<<endl;
cin>>key;
int result=binary(arr,n,key);

if(result==-1){

    cout<<"error"<<endl;
}
else{
cout<<"key at index:"<<result<<endl;
}

}