#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

int main() {
    fastio;
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        bool hasOdd = false;
        rep(i, 0, n) {
            int x;
            cin >> x;
            if (x & 1) hasOdd = true;
        }
        cout << (hasOdd ? "first\n" : "second\n");
    }
    return 0;
}