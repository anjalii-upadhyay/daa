#include <iostream>
#include <vector>
#include <string>
#include <chrono>
using namespace std;

// Build the LPS (Longest Proper Prefix which is also Suffix) table
vector<int> buildLPS(const string &pattern) {
    int m = (int)pattern.size();
    vector<int> lps(m, 0);

    int len = 0; // length of previous longest prefix suffix
    int i = 1;

    while (i < m) {
        if (pattern[i] == pattern[len]) {
            lps[i] = ++len;
            i++;
        } else {
            if (len != 0)
                len = lps[len - 1]; // fall back using lps
            else {
                lps[i] = 0;
                i++;
            }
        }
    }
    return lps;
}

// KMP search - returns all positions where pattern is found in text
vector<int> KMPSearch(const string &text, const string &pattern, const vector<int> &lps) {
    int n = (int)text.size(), m = (int)pattern.size();
    vector<int> matchPositions;

    int i = 0; // index for text
    int j = 0; // index for pattern

    while (i < n) {
        if (text[i] == pattern[j]) {
            i++;
            j++;
        }

        if (j == m) {
            // Pattern found at index i - j
            matchPositions.push_back(i - j);
            // Use lps to slide pattern and continue searching
            j = lps[j - 1];
        } else if (i < n && text[i] != pattern[j]) {
            if (j != 0)
                j = lps[j - 1]; // skip using lps (avoid redundant comparisons)
            else
                i++;
        }
    }
    return matchPositions;
}

// Trim carriage return and spaces from end (handles Windows line endings)
void trim(string &s) {
    while (!s.empty() && (s.back() == '\r' || s.back() == ' '))
        s.pop_back();
}

int main() {
    string text, pattern;

    cout << "Enter text: ";
    getline(cin, text);
    cout << "Enter pattern: ";
    getline(cin, pattern);

    trim(text);
    trim(pattern);

    int m = (int)pattern.size();

    // Build LPS table
    vector<int> lps = buildLPS(pattern);

    // Display LPS table
    cout << "\n--- LPS (Longest Proper Prefix Suffix) Table ---\n";
    cout << "Pattern: ";
    for (int i = 0; i < m; i++) cout << pattern[i] << "  ";
    cout << "\nIndex:   ";
    for (int i = 0; i < m; i++) cout << i << "  ";
    cout << "\nLPS:     ";
    for (int i = 0; i < m; i++) cout << lps[i] << "  ";
    cout << "\n";

    // Start timer
    auto start = chrono::high_resolution_clock::now();

    // Run KMP search
    vector<int> positions = KMPSearch(text, pattern, lps);

    // Stop timer
    auto end = chrono::high_resolution_clock::now();
    double timeTaken = chrono::duration<double, micro>(end - start).count();

    // Display results
    cout << "\n--- Search Results ---\n";
    if (positions.empty()) {
        cout << "Pattern not found in the text.\n";
    } else {
        cout << "Pattern found at index: ";
        for (int pos : positions) cout << pos << " ";
        cout << "\nTotal occurrences: " << positions.size() << "\n";
    }

    cout << fixed;
    cout << "\nTime taken to find pattern: " << timeTaken << " microseconds\n";

    return 0;
}
