#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (b) - 1; i >= (a); --i)
#define all(x) begin(x), end(x)
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

int main() {
    fastio;
    string s;
    cin >> s;
    int n = sz(s);
    int char_id[26];
    fill(char_id, char_id + 26, -1);
    int k = 0;
    for (char c : s) {
        if (char_id[c - 'a'] == -1) char_id[c - 'a'] = k++;
    }
    if (k == 1) {
        cout << 1LL * n * (n + 1) / 2 << '\n';
        return 0;
    }

    vector<array<int, 25>> states(n + 1);
    int cnt[26] = {};
    states[0].fill(0);
    rep(i, 1, n + 1) {
        ++cnt[char_id[s[i - 1] - 'a']];
        states[i].fill(0);
        rep(j, 1, k) states[i][j - 1] = cnt[j] - cnt[0];
    }
    sort(all(states));
    ll ans = 0;
    int i = 0;
    while (i <= n) {
        int j = i + 1;
        while (j <= n && states[j] == states[i]) ++j;
        ll len = j - i;
        ans += len * (len - 1) / 2;
        i = j;
    }
    cout << ans << '\n';
    return 0;
}
