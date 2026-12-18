#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define sz(x) (int)(x).size()
using ll = long long;

string numStr;
ll memo[20][11][2];

ll dfs(int pos, int prev, bool started, bool tight) {
    if (pos == sz(numStr)) return 1;
    if (!tight && memo[pos][prev][started] != -1) return memo[pos][prev][started];

    int limit = tight ? (numStr[pos] - '0') : 9;
    ll res = 0;

    for (int d = 0; d <= limit; ++d) {
        if (started && d == prev) continue;
        bool nextStarted = started || (d != 0);
        int nextPrev = nextStarted ? d : 10;
        res += dfs(pos + 1, nextPrev, nextStarted, tight && (d == limit));
    }

    if (!tight) memo[pos][prev][started] = res;
    return res;
}

ll countValid(ll x) {
    if (x < 0) return 0;
    numStr = to_string(x);
    memset(memo, -1, sizeof(memo));
    return dfs(0, 10, false, true);
}

int main() {
    fastio;
    ll a, b;
    cin >> a >> b;
    cout << countValid(b) - countValid(a - 1) << '\n';
    return 0;
}