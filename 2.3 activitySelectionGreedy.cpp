#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

struct Activities{
    int start;
    int finish;
};

bool compare(Activities a, Activities b){
    return a.finish < b.finish;
}

int main(){
    int n;
    cout<<"Enter number of activities: ";
    cin>>n;

    vector<Activities> act(n);
    cout<<"Enter start and finish times of activities: "<<endl;
    for(int i=0;i<n;i++){
        cin>>act[i].start>>act[i].finish;
    }

    sort(act.begin(),act.end(),compare);

    int finishTime=act[0].finish;

    cout<<"Selected Activities: "<<endl;
    cout<<"Activity 1 : "<<act[0].start<<" - "<<act[0].finish<<endl;
    for(int i=1;i<n;i++){
        if(act[i].start>=finishTime){
            cout<<"Activity "<<i+1<<" : "<<act[i].start<<" - "<<act[i].finish<<endl;
            finishTime=act[i].finish;
        }
    }
    return 0;
}