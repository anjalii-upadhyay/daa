#include <iostream>
#include <cstring>
using namespace std;

#define NO_OF_CHARS 256

// Preprocessing for bad character rule
void badCharHeuristic(char pattern[], int m, int badChar[]) {

    for (int i = 0; i < NO_OF_CHARS; i++)
        badChar[i] = -1;

    for (int i = 0; i < m; i++)
        badChar[(int)pattern[i]] = i;
}

// Boyer Moore search
void search(char text[], char pattern[]) {

    int n = strlen(text);
    int m = strlen(pattern);

    int badChar[NO_OF_CHARS];

    badCharHeuristic(pattern, m, badChar);

    int shift = 0;
    bool found = false;

    while (shift <= (n - m)) {

        int j = m - 1;

        // match from right side
        while (j >= 0 && pattern[j] == text[shift + j])
            j--;

        if (j < 0) {
            cout << "Pattern found at index: " << shift << endl;
            found = true;

            shift += (shift + m < n) ? m - badChar[text[shift + m]] : 1;
        }
        else {
            shift += max(1, j - badChar[text[shift + j]]);
        }
    }

    if (!found)
        cout << "Pattern not found";
}

int main() {

    char text[200], pattern[50];

    cout << "Enter text: ";
    cin.getline(text, 200);

    cout << "Enter pattern: ";
    cin.getline(pattern, 50);

    search(text, pattern);

    return 0;
}
/*
Why BM is Fast?: Starts comparison from right side, Skips multiple characters at once, Uses preprocessed shift table
tc: BC: o(n/m), AC: o(n), WC: o(nm)
sc: O(1)
*/
