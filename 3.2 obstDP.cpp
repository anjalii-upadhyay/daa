#include<iostream>
#include<vector>
#include<climits>
#include<iomanip>
using namespace std;

int main(){
    int n;
    cout<<"Enter number of keys: ";
    cin>>n;

    vector<double> p(n+1), q(n+1);
    cout<<"Enter successful search probablities: "<<endl;
    for(int i=1;i<=n;i++){
        cin>>p[i];
    }

    cout<<"Enter unsuccessful search probablities:"<<endl;
    for(int i=0;i<=n;i++){
        cin>>q[i];
    }

    vector<vector<double>> cost(n+1, vector<double>(n+1));
    vector<vector<double>> weight(n+1, vector<double>(n+1));
    vector<vector<int>> root(n+1, vector<int>(n+1));

    for(int i=0;i<=n;i++){
        for(int j=0;j<=n;j++){
            if(i==j){
                cost[i][i]=q[i];
                weight[i][i]=q[i];
                root[i][i]=0;
            }
            else{
                cost[i][j]=0;
                weight[i][j]=0;
                root[i][j]=0;
            }
        }
    }

    for(int len=1;len<=n;len++){
        for(int i=0;i<=n-len;i++){
            int j=i+len;
            cost[i][j]=999999;

            weight[i][j]=weight[i][j-1]+p[j]+q[j];

            for(int r=i+1;r<=j;r++){
                double tempcost=cost[i][r-1]+cost[r][j]+weight[i][j];

                if(tempcost<cost[i][j]){
                    cost[i][j]=tempcost;
                    root[i][j]=r;
                }
            }
        }
    }

    cout<<"Minimum search cost= "<<cost[0][n]<<endl;
    cout<<"Root of obst: "<<root[0][n]<<endl;
    cout<<fixed<<setprecision(2);
    cout<<"\nCost Table\n";
    cout<<"     ";
    for(int j=0;j<=n;j++){
        cout<<setw(8)<<j;
    }
    cout<<endl;
    for(int i=0;i<=n;i++){
        cout<<setw(3)<<i<<": ";
        for(int j=0;j<=n;j++){
            if(j>=i){
                cout<<setw(8)<<cost[i][j];
            }
            else cout<<setw(8)<<"-";
        }
        cout<<endl;
    }

    cout<<"\nRoot Table\n";
    cout<<"     ";
    for(int j=0;j<=n;j++){
        cout<<setw(8)<<j;
    }
    cout<<endl;
    for(int i=0;i<=n;i++){
        cout<<setw(3)<<i<<": ";
        for(int j=0;j<=n;j++){
            if(j>=i){
                cout<<setw(8)<<root[i][j];
            }
            else cout<<setw(8)<<"-";
        }
        cout<<endl;
    }
    return 0;
}