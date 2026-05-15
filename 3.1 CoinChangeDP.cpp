#include<iostream>
#include<vector>
#include<climits>
using namespace std;

int main(){
    int n,reqamt;
    cout<<"Enter number of denominations: ";
    cin>>n;

    vector<int> coins(n);
    cout<<"Enter the denominations: "<<endl;
    for(int i=0;i<n;i++){
        cin>>coins[i];
    }

    cout<<"Enter required amount: ";
    cin>>reqamt;

    vector<int> dp(reqamt+1, INT_MAX);
    dp[0]=0;
    for(int i=1;i<=reqamt;i++){
        for(int j=0;j<n;j++){
            if(coins[j]<=i && dp[i-coins[j]]!=INT_MAX){
                dp[i]=min(dp[i],dp[i-coins[j]]+1);
            }
        }
    }

    if(dp[reqamt]==INT_MAX){
        cout<<"Can't make required amount with given denominations..!";
        return 0;
    }

    cout<<"Coins Used:"<<endl;
    int remamt=reqamt;
    while(remamt>0){
        for(int i=0;i<n;i++){
            if(coins[i]<=remamt && dp[remamt-coins[i]]==dp[remamt]-1){
                cout<<coins[i]<<" ";
                remamt-=coins[i];
                break;
            }
        }
    }
    return 0;
}