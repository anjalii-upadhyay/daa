#include <iostream>
#include <climits>
using namespace std;

#define INF INT_MAX
#define MAX 10

int n;
int finalPath[MAX];
bool visited[MAX];
int finalCost = INF;

// copy current path to final path
void copyPath(int currPath[]) {
    for (int i = 0; i < n; i++)
        finalPath[i] = currPath[i];
}

// find minimum edge cost from a city
int firstMin(int graph[MAX][MAX], int i) {
    int min = INF;
    for (int j = 0; j < n; j++) {
        if (i != j && graph[i][j] < min)
            min = graph[i][j];
    }
    return min;
}

// find second minimum edge cost
int secondMin(int graph[MAX][MAX], int i) {
    int first = INF, second = INF;

    for (int j = 0; j < n; j++) {
        if (i == j) continue;

        if (graph[i][j] <= first) {
            second = first;
            first = graph[i][j];
        }
        else if (graph[i][j] <= second) {
            second = graph[i][j];
        }
    }
    return second;
}

// recursive function
void TSPRec(int graph[MAX][MAX], int currBound, int currWeight,
            int level, int currPath[]) {

    if (level == n) {
        if (graph[currPath[level - 1]][currPath[0]] != 0) {

            int currRes = currWeight +
                          graph[currPath[level - 1]][currPath[0]];

            if (currRes < finalCost) {
                finalCost = currRes;
                copyPath(currPath);
            }
        }
        return;
    }

    for (int i = 0; i < n; i++) {

        if (graph[currPath[level - 1]][i] != 0 && !visited[i]) {

            int tempBound = currBound;
            currWeight += graph[currPath[level - 1]][i];

            int boundReduction;
            if (level == 1)
                boundReduction = (firstMin(graph, currPath[level - 1]) +
                                  firstMin(graph, i)) / 2;
            else
                boundReduction = (secondMin(graph, currPath[level - 1]) +
                                  firstMin(graph, i)) / 2;

            currBound -= boundReduction;

            if (currBound + currWeight < finalCost) {

                currPath[level] = i;
                visited[i] = true;

                TSPRec(graph, currBound, currWeight, level + 1, currPath);
            }

            // backtrack
            currWeight -= graph[currPath[level - 1]][i];
            currBound = tempBound;

            for (int j = 0; j < n; j++)
                visited[j] = false;

            for (int j = 0; j < level; j++)
                visited[currPath[j]] = true;
        }
    }
}

// main function
void TSP(int graph[MAX][MAX]) {

    int currPath[MAX];
    int currBound = 0;

    for (int i = 0; i < n; i++)
        currBound += (firstMin(graph, i) + secondMin(graph, i));

    currBound = (currBound % 2 == 0) ? currBound / 2 : currBound / 2 + 1;

    for (int i = 0; i < n; i++)
        visited[i] = false;

    currPath[0] = 0;
    visited[0] = true;

    TSPRec(graph, currBound, 0, 1, currPath);
}

int main() {

    int graph[MAX][MAX];

    cout << "Enter number of cities: ";
    cin >> n;

    cout << "Enter distance matrix:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> graph[i][j];

    TSP(graph);

    cout << "\nMinimum Cost = " << finalCost << endl;

    cout << "Path: ";
    for (int i = 0; i < n; i++)
        cout << finalPath[i] << " -> ";
    cout << "0";

    return 0;
}
/*
DP: “Solve and store all subproblems”
B&B: “Explore smartly and ignore bad paths early”

Enter number of cities: 4
Enter distance matrix:
0 10 15 20
5 0 9 10
6 13 0 12
8 8 9 0

Minimum Cost = 39
Path: 0 -> 1 -> 2 -> 3 -> 0
*/
