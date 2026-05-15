#include<iostream>
#include<vector>
#include<string>
using namespace std;

int main(){
    string text,pattern;
    cout<<"Enter text: ";
    cin>>text;

    cout<<"Enter pattern: ";
    cin>>pattern;

    int n=text.size();
    int m=pattern.size();
    vector<int> positions;
    for(int i=0;i<=n-m;i++){
        int j=0;
        while(j<m && text[i+j]==pattern[j]){
            j++;
        }
        if(j==m){
            positions.push_back(i);
        }
    }

    if(positions.empty()){
        cout<<"Pattern not found in text..!"<<endl;
        return 0;
    }

    cout<<"Match found at locations: ";
    for(int i=0;i<positions.size();i++){
        cout<<positions[i]<<" ";
    }
    return 0;
}