#include <iostream>
#include <cmath>
using namespace std;

int largeIntMul(int x, int y){
    int x1=x, y1=y, cnt=0;
    while(x1>0){
        x1=x1/10;
        cnt++;
    }
    if(cnt==1) return x*y;

    int a,b,c,d,m;
    m=(int)pow(10,cnt/2);
    a=(x/m)*m;
    b=x%m;
    c=(y/m)*m;
    d=y%m;

    int s1,s2,s3;
    s1=a*c;
    s2=b*d;
    s3=(a*d)+(b*c);

    return s1+s3+s2;
}

int main(){
    int x,y;
    cin>>x>>y;
    cout<<largeIntMul(x,y)<<endl;
}