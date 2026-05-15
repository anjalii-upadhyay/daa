#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

struct Jobs{
    int jobID;
    int deadline;
    int profit;
};

bool compare(Jobs a, Jobs b){
    return a.profit > b.profit;
}

int main(){
    int n;
    cout<<"Enter number of jobs: ";
    cin>>n;

    vector<Jobs> job(n);
    cout<<"Enter the jobID, deadline and profit for each job:"<<endl;
    for(int i=0;i<n;i++){
        cin>>job[i].jobID>>job[i].deadline>>job[i].profit;
    }
    sort(job.begin(),job.end(),compare);

    int maxdl=job[0].deadline;
    for(int i=1;i<n;i++){
        maxdl=max(maxdl,job[i].deadline);
    }

    vector<int> slot(maxdl,-1);
    int profit=0;
    for(int i=0;i<n;i++){
        for(int j=job[i].deadline-1;j>=0;j--){
            if(slot[j]==-1){
                slot[j]=job[i].jobID;
                profit+=job[i].profit;
                cout<<"Job "<<job[i].jobID<<" is scheduled at: "<<j+1<<" and Profit = "<<profit<<endl;
                break;
            }
        }
    }

    cout<<"\nSelected Jobs:"<<endl;

    for(int i=0;i<slot.size();i++){
        if(slot[i]!=-1){
            cout<<"Slot "<<i+1<<" -> Job "<<slot[i]<<endl;
        }
    }

    cout<<"\nTotal Profit: "<<profit;

    return 0;
}