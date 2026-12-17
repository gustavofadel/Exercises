#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define pb push_back
using vi = vector<int>;

int main() {
    fastio;
    int n;
    cin >> n;

    vi a(n + 1), st;
    st.reserve(n);

    rep(i, 1, n + 1) {
        cin >> a[i];
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        cout << (st.empty() ? 0 : st.back()) << (i == n ? '\n' : ' ');
        st.pb(i);
    }

    return 0;
}