#include<bits/stdc++.h>
using namespace std;


int patition(int arr [],int s,int e)/*Suppose you have arr = [4, 2, 6, 1, 3] with pivot = 4:

Initial state: i = 0, j = 4, pIndex = 2 (after pivot placement).
First iteration:
arr[i] = 4 (not < pivot), so no i++.
arr[j] = 3 (> pivot), so j-- → j = 3.
Swap arr[i] = 4 with arr[j] = 3: arr = [3, 2, 4, 1, 6].
Increment i → i = 1, Decrement j → j = 2.*/

{
    int pivot=arr[s];
    int count=0;
    for(int i=s+1; i<=e; i++)
    {
        if(arr[i]<pivot)
        {
            count++;
        }
    }

    int pIndex=s+count;
    //swap(arr[s],arr[pIndex]);
    int temp=arr[s];
    arr[s]=arr[pIndex];
    arr[pIndex]=temp;

int i=s,j=e;

while( i<pIndex && j>pIndex)
{
    if(arr[i]<pivot)
    {
        i++;

    }
    if(arr[j]>pivot)
    {
        j++;
    }

if(i<pIndex && j>pIndex){
//swap(arr[i++],arr[j++]);

int temp = arr[i];
arr[i] = arr[j];
arr[j] = temp;
i++;
j--;

}

}

return pIndex;
}

void quick(int arr[],int s,int e)

{
    //base case
    if(s>=e)
    {
        return;
    }

    //partition
    int p=patition(arr,s,e);

    //lest side sort
    quick(arr,s,p-1);
    //right side sort
    quick(arr,p+1,e);

}


void print (int arr[],int n)

{
    for(int i=0; i<n; i++)
    {
        cout<<arr[i]<<" ";
    }
    cout<<endl;
}




int main()
{
    int n;
    cout<<"enter array size:"<<endl;
    cin>>n;
    int arr[n];
    cout<<"enter array elements:"<<endl;
    for(int i=0; i<n; i++)
    {
        cin>>arr[i];
    }
    cout<<"Original array:"<<endl;
    print(arr,n);
//quicksort

    quick(arr,0,n-1);

    cout<<"sorted array:"<<endl;
    print(arr,n);

}
