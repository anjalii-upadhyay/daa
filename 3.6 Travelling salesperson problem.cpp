#include <iostream>
#include <climits>
using namespace std;

#define MAXN 15
#define INF INT_MAX

int n;
int graph[MAXN][MAXN];
int dp[1 << MAXN][MAXN];
int parent[1 << MAXN][MAXN];   // To store path

int min(int a, int b) {
    return (a < b) ? a : b;
}

int tsp(int mask, int pos) {

    // If all cities visited
    if (mask == (1 << n) - 1)
        return graph[pos][0];

    if (dp[mask][pos] != -1)
        return dp[mask][pos];

    int ans = INF;

    for (int city = 0; city < n; city++) {

        if ((mask & (1 << city)) == 0) {

            int newAns = graph[pos][city] +
                         tsp(mask | (1 << city), city);

            if (newAns < ans) {
                ans = newAns;
                parent[mask][pos] = city;   // store next city
            }
        }
    }

    dp[mask][pos] = ans;
    return ans;
}

void printPath() {

    int mask = 1;
    int pos = 0;

    cout << "Path: 0 ";

    while (mask != (1 << n) - 1) {

        int next = parent[mask][pos];
        cout << "-> " << next << " ";

        mask = mask | (1 << next);
        pos = next;
    }

    cout << "-> 0";   // return to start
}

int main() {

    cout << "Enter number of cities: ";
    cin >> n;

    cout << "Enter distance matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> graph[i][j];

    // Initialize dp
    for (int i = 0; i < (1 << n); i++)
        for (int j = 0; j < n; j++)
            dp[i][j] = -1;

    int result = tsp(1, 0);

    cout << "\nMinimum Cost = " << result << endl;

    printPath();

    return 0;
}
/*
Enter number of cities: 4
Enter distance matrix:
0 10 15 20
5 0 9 10
6 13 0 12
8 8 9 0

Minimum Cost = 35
Path: 0 -> 1 -> 3 -> 2 -> 0

1. Delivery & Logistics Optimization: Used by courier companies to minimize travel distance, Helps reduce fuel cost and time.
2. Airline Route Planning: Determines optimal route covering multiple cities.
O(n²2n) time and O(n2n) space.
*/
