#include <bits/stdc++.h>
using namespace std;

int main() {
    unordered_map<string, int> freq;
    char ch;

    while (cin.get(ch)) {
        if (isalpha(ch)) {
            string w;
            w.push_back(tolower(ch));
            while (cin.get(ch) && isalpha(ch))
                w.push_back(tolower(ch));
            freq[w]++;
        }
    }

    int cnt = 0;
    for (auto it = freq.begin(); it != freq.end() && cnt < 5; ++it) {
        if (cnt > 0) cout << "\n";
        cout << it->first << ":" << it->second << " ";
        cnt++;
    }
    cout << "\n";
}