#include<iostream>
#include<vector>
using namespace std;

int main(){
    int n;
    cout<<"Enter number of items: ";
    cin>>n;

    int maxW;
    cout<<"Enter max wt: ";
    cin>>maxW;

    vector<int> weight(n), value(n);
    for(int i=0;i<n;i++){
        cout<<"Enter weight and value of item "<<i+1<<": ";
        cin>>weight[i]>>value[i];
    }

    vector<vector<int>> dp(n+1, vector<int>(maxW+1,0));
    for(int i=1;i<=n;i++){
        for(int w=0;w<=maxW;w++){
            dp[i][w]=dp[i-1][w];

            if(weight[i-1]<=w){
                dp[i][w]=max(dp[i][w],dp[i-1][w-weight[i-1]]+value[i-1]);
            }
        }
    }

    vector<int> selected;
    int w=maxW;
    for(int i=n;i>0;i--){
        if(dp[i][w]!=dp[i-1][w]){
            selected.push_back(i);
            w-=weight[i-1];
        }
    }

    cout<<"Max profit/value: "<<dp[n][maxW]<<endl;
    cout<<"Selected items: ";
    for(int i=selected.size()-1;i>=0;i--)
        cout<<selected[i]<<" ";
    return 0;
}