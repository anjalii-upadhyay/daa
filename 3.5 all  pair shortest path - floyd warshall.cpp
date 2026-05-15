#include <iostream>
using namespace std;

#define INF 99999

int main() {
    int n;

    cout << "Enter number of vertices: ";
    cin >> n;

    int dist[n][n];

    cout << "Enter adjacency matrix (enter 99999 for INF):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> dist[i][j];

    // Floyd Warshall Algorithm
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
            }
        }
    }

    cout << "\nShortest Distance Matrix:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << dist[i][j] << " ";
        cout << endl;
    }

    return 0;
}
/*
INF 99999 - infinity

O(n^3) - TC
O(n^2) - Sc

Floyd–Warshall is used when we need the shortest distance between every pair of nodes in a weighted graph.

applications:
1. Navigation Systems (GPS)
Finds shortest distance between every pair of cities.
Used in route planning and traffic management.
2. Computer Network Routing
Determines shortest path between all routers in a network.
Helps in efficient data transmission.
3. Social Network Analysis
Finds shortest connection between any two users.
Measures closeness and influence.
4. Campus / Building Layout Planning
Calculates shortest walking path between all buildings.
Useful in emergency planning.
5. Airline / Railway Route Optimization
Computes shortest travel cost between all stations or airports.
*/
