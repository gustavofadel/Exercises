#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
using ll = long long;

int main() {
    fastio;
    int q;
    cin >> q;

    while (q--) {
        ll k;
        cin >> k;
        k--;

        ll len = 1;
        ll count = 9;
        ll start = 1;

        while (k / len >= count) {
            k -= count * len;
            len++;
            count *= 10;
            start *= 10;
        }

        ll num = start + k / len;
        string s = to_string(num);
        cout << s[k % len] << '\n';
    }

    return 0;
}