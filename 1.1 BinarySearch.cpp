#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int BinarySearch(vector<int> &arr, int n, int key){
    int low=0,high=n-1;

    while(low<=high){
        int mid=low+(high-low)/2;
        cout<<"mid: "<<mid<<endl;
        if(arr[mid]==key){
            return mid;
        }
        else{
            if(key<arr[mid]){
                high=mid-1;
            }
            else{
                low=mid+1;
            }
        }
    }
    return -1;
}

int main(){
    int n,key;
    cout<<"Enter size of array: ";
    cin>>n;

    vector<int> arr(n);
    cout<<"Enter elements of array: ";
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }

    sort(arr.begin(),arr.end());
    cout<<"sorted"<<endl;
    for(int i=0;i<n;i++){
        cout<<arr[i];
    }
    cout<<"\nEnter the key you want to search: ";
    cin>>key;
    int result=BinarySearch(arr,n,key);

    if(result==-1) cout<<"Key not found..!";
    else cout<<"Key present at index "<<result;
}

// Time Complexity?
// O(logn)

// Best Case?
// O(1)

// Worst Case?
// O(logn)