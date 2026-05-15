#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

int main(){
    int n;
    cout<<"Enter no of coins: ";
    cin>>n;

    vector<int> coins(n);
    cout<<"Enter the coin values: ";
    for(int i=0;i<n;i++){
        cin>>coins[i];
    }

    sort(coins.rbegin(),coins.rend());
    
    int amt;
    cout<<"Enter the amount: ";
    cin>>amt;

    cout<<"Coins used: "<<endl;
    for(int i=0;i<coins.size();i++){
        while(coins[i]<=amt){
            amt-=coins[i];
            cout<<coins[i]<<" ";
        }
    }
    if(amt>0){
        cout<<"\nAmount cannot be formed";
    }
    return 0;
}