#include<iostream>
#include<vector>
#include<cstdlib>
#include<ctime>
using namespace std;

void quickSort(vector<int> &arr, int low, int high){
    if(low>=high) return;
    int start=low;
    int end=high;
    int randpart=low+rand()%(high-low+1);
    int pivot=arr[randpart];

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
    srand(time(0));
    int n;
    cout<<"Enter number of elements: ";
    cin>>n;

    vector<int> arr(n);
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }

    quickSort(arr,0,n-1);

    for(int i=0;i<n;i++){
        cout<<arr[i]<<" ";
    }
    return 0;
}