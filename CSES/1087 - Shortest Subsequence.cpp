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
    const string dna = "ACGT";
    auto idx = [](char c) {
        if (c == 'A') return 0;
        if (c == 'C') return 1;
        if (c == 'G') return 2;
        return 3;
    };
    string ans;
    int mask = 0;
    for (char c : s) {
        mask |= 1 << idx(c);
        if (mask == 15) {
            ans.pb(c);
            mask = 0;
        }
    }
    rep(i, 0, 4) {
        if (!(mask & (1 << i))) {
            ans.pb(dna[i]);
            break;
        }
    }
    cout << ans << '\n';
    return 0;
}
