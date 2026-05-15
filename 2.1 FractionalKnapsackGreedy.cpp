#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

struct Item{
    int weight;
    int value;
    double ratio;
};

bool compare(Item a, Item b){
    return a.ratio > b.ratio;
}

int main(){

    int n;
    cout<<"Enter number of items:";
    cin>>n;

    vector<Item> items(n);

    for(int i=0;i<n;i++){
        cout<<"Enter weight and value of item "<<i+1<<":";
        cin>>items[i].weight>>items[i].value;

        items[i].ratio=(double)items[i].value/items[i].weight;
    }

    int wtM;
    cout<<"Enter maximum weight:";
    cin>>wtM;

    sort(items.begin(),items.end(),compare);

    double remainingWT=wtM;
    double profit=0;

    for(int i=0;i<items.size();i++){
        if(items[i].weight<=remainingWT){
            remainingWT-=items[i].weight;
            cout<<"Added weight: "<<items[i].weight<<endl;
            profit+=items[i].value;
            cout<<"Added profit: "<<profit-items[i].value<<" + "<<items[i].value<<" = "<<profit<<endl;
        }
        else{
            double r=remainingWT/items[i].weight;
            cout<<"Added weight: "<<r*items[i].weight<<endl;
            profit+=r*items[i].value;
            cout<<"Added profit: "<<profit-(r*items[i].value)<<" + "<<r*items[i].value<<" = "<<profit<<endl;
            break;
        }
    }
    return 0;
}