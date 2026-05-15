#include <iostream>
#include<vector>
#include<algorithm>
using namespace std;

void minMax(vector<int> &arr, int &min, int &max, int low, int high){
    if(low==high){
        min = max = arr[low];
        return;
    }
    if(low==high-1){
        if(arr[low]<arr[high]){
            min=arr[low]; 
            max=arr[high];
        } 
        else{
            min=arr[high];
            max=arr[low];
        } 
        return;
    }

    else{
        int mid=(low+high)/2;
        int minL,maxL, minR, maxR;
        minMax(arr, minL, maxL, low, mid);
        minMax(arr, minR, maxR, mid+1, high);

        if(minL<minR){
            min=minL;
        }
        else{
            min=minR;
        }
        if(maxL>maxR){
            max=maxL;
        }
        else{
            max=maxR;
        }   
    }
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
    int min,max;
    minMax(arr, min, max, 0, n-1);

    cout<<"Minimum element: "<<min<<endl;
    cout<<"Maximum element: "<<max<<endl;

    return 0;
}

// Time Complexity
// O(n)