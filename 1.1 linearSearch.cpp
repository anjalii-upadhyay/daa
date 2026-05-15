#include <iostream>
#include<vector>
using namespace std;


int LinearSearch(vector<int> &arr,int n, int key){
    for(int i=0; i<n; i++){
        if(arr[i]==key){
            return i;
        }
    }

    return -1;
}


int main(){
    int n,key;
    cout<<"Enter the size of array: ";
    cin>>n;

    vector<int> arr(n);
    cout<<"Enter the elements of array: ";
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }

    cout<<"Enter the key you want to search: ";
    cin>>key;

    int res=LinearSearch(arr,n,key);
    if(res==-1)
        cout<<"Key not found in array..!"<<endl;

    else
        cout<<"Key found at index "<<res<<endl;
}