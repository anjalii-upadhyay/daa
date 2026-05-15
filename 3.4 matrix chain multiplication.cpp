#include <iostream>
#include <climits>
using namespace std;

int main() {
    int n;

    cout << "Enter number of matrices: ";
    cin >> n;

    int p[n + 1];

    cout << "Enter dimensions array (size " << n + 1 << "): ";
    for (int i = 0; i <= n; i++)
        cin >> p[i];

    int m[n + 1][n + 1];

    // Cost is 0 when multiplying one matrix
    for (int i = 1; i <= n; i++)
        m[i][i] = 0;

    // L = chain length
    for (int L = 2; L <= n; L++) {
        for (int i = 1; i <= n - L + 1; i++) {
            int j = i + L - 1;
            m[i][j] = INT_MAX;

            for (int k = i; k < j; k++) {
                int q = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];

                if (q < m[i][j])
                    m[i][j] = q;
            }
        }
    }

    cout << "Minimum number of multiplications = " << m[1][n];

    return 0;
}
/*
O(n^3) - TC
O(n^2) - Sc

n computer graphics, when displaying a 3D object on screen, we apply multiple transformations:

Scaling (change size)
Rotation (rotate object)
Translation (move object)
Projection (convert 3D ? 2D screen)

Each transformation is represented as a matrix.

Suppose we have 4 transformation matrices:

T=S×R×Tr×P

The final result is the same no matter how we group them,
but the number of multiplications differs depending on order.

?? Matrix Chain Multiplication helps decide
which order minimizes computation time.

This is very important in:

?? Game development
?? Animation
?? AR/VR systems
*/

