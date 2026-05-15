#include<iostream>
#include<cstring>
using namespace std;

#define d 256
#define q 101

int main(){
    char text[200], pattern[50];
    cout<<"Enter text: ";
    cin.getline(text,200);

    cout<<"Enter pattern: ";
    cin.getline(pattern,50);
    int p=0,t=0,h=1;

    int n=strlen(text);
    int m=strlen(pattern);

    for(int i=0;i<m-1;i++){
        h=(d*h)%q;
    }

    for(int i=0;i<m;i++){
        p=(d*p+pattern[i])%q;
        t=(d*t+text[i])%q;
    }
    
    bool found=false;
    for(int i=0;i<=n-m;i++){
        if(p==t){
            int j;
            for(j=0;j<m;j++){
                if(text[i+j]!=pattern[j]) break;
            }
            if(j==m){
                cout<<"Pattern found at index: "<<i<<endl;
                found =true;
            }
        }

        if(i<n-m){
            t=(d*(t-text[i]*h)+text[i+m])%q;
            if(t<0) t+=q;
        }
    }
    
    if(!found){
        cout<<"Pattern not found in text..!";
        return 0;
    }

    return 0;
}