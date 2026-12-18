#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define sz(x) (int)(x).size()

int main() {
    fastio;
    string s;
    cin >> s;

    int n = sz(s);
    int i = 0, j = 1, k = 0;
    while (i < n && j < n && k < n) {
        char a = s[(i + k) % n];
        char b = s[(j + k) % n];
        if (a == b) {
            ++k;
        } else {
            if (a > b) i += k + 1;
            else j += k + 1;
            if (i == j) ++j;
            k = 0;
        }
    }

    int start = min(i, j);
    cout << s.substr(start) << s.substr(0, start) << '\n';
    return 0;
}
