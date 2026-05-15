#include <iostream>
#include <vector>
using namespace std;

void merge(vector<int> &arr, int left, int mid, int right){
    vector<int> arrL;
    vector<int> arrR;
    for(int i=left;i<=mid;i++){
        arrL.push_back(arr[i]);
    }
    for(int i=mid+1;i<=right;i++){
        arrR.push_back(arr[i]);
    }
    int l=0,r=0,o=left;
    while(l<arrL.size() && r<arrR.size()){
        if(arrL[l]<arrR[r]){
            arr[o]=arrL[l];
            l++;
            o++;
        }
        else{
            arr[o]=arrR[r];
            r++;
            o++;
        }
    }
    if(l==arrL.size()){
        while(r<arrR.size()){
            arr[o]=arrR[r];
            o++;
            r++;
        }
    }

    if(r==arrR.size()){
        while(l<arrL.size()){
            arr[o]=arrL[l];
            o++;
            l++;
        }
    }
    
}

void mergeSort(vector<int> &arr, int left, int right){
    if(left>=right) return;

    int mid=(left+right)/2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid+1, right);
    merge(arr, left, mid, right);
}

int main(){
    int n;
    cin>>n;
    vector<int> arr(n);
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    mergeSort(arr, 0, n-1);
    for(int i=0;i<n;i++){
        cout<<arr[i]<<" ";
    }
}