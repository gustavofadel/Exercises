#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)

int main() {
    fastio;
    int n;
    cin >> n;

    rep(i, 0, n) {
        rep(j, 0, n) {
            cout << (i ^ j) << (j + 1 == n ? '\n' : ' ');
        }
    }

    return 0;
}