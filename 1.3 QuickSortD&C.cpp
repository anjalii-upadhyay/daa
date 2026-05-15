#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

void quickSort(vector<int> &arr, int low, int high){
    if(low>=high) return;
    int start=low;
    int end=high;
    int mid=(start+end)/2;
    int pivot=arr[mid];
    while(start<=end){
        while(arr[start]<pivot) start++;
        while(arr[end]>pivot) end--;

        if(start<=end){
            swap(arr[start],arr[end]);
            start++;
            end--;
        }
    }
    quickSort(arr,low,end);
    quickSort(arr,start,high);
}

int main(){
    int n;
    cout<<"Enter size of array: ";
    cin>>n;

    vector<int> arr(n);
    cout<<"Enter elements of array: ";
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    quickSort(arr, 0, n-1);

    cout<<"Sorted array: ";
    for(int i=0;i<n;i++){
        cout<<arr[i]<<" ";
    }
    cout<<endl;

    return 0;
}