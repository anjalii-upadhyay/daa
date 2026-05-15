#include<iostream>
#include<vector>
#include<algorithm>
#include<queue>
#include<string>
using namespace std;

struct Node{
    char ch;
    int freq;

    Node* left;
    Node* right;
};

struct compare{
    bool operator()(Node* a, Node* b){
        return a->freq > b->freq;
    }
};

void printcode(Node* root, string code){
    if(root==NULL) return;
    if(root->left==NULL && root->right==NULL){
        cout<<root->ch<<" : "<<code<<endl;
    }

    printcode(root->left, code+"0");
    printcode(root->right, code+"1");
}
int main(){
    int n;
    cout<<"Enter number of characters: ";
    cin>>n;

    priority_queue<Node*, vector<Node*>, compare> minHeap;
    cout<<"Enter characters and their frequency:"<<endl;
    for(int i=0;i<n;i++){
        Node* newnode=new Node();
        cin>>newnode->ch>>newnode->freq;
        newnode->left=NULL;
        newnode->right=NULL;
        minHeap.push(newnode);
    }
    while(minHeap.size()>1){
        Node* firstnode=minHeap.top();
        minHeap.pop();
        Node* secondnode=minHeap.top();
        minHeap.pop();
        Node* newnode=new Node();
        newnode->freq=firstnode->freq+secondnode->freq;
        newnode->left=firstnode;
        newnode->right=secondnode;
        newnode->ch='$';
        minHeap.push(newnode);
    }
    
    printcode(minHeap.top(),"");
}