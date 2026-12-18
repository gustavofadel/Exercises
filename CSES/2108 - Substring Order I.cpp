#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;

vi buildSA(const string &s) {
    string t = s;
    t.push_back(char(0));
    int n = sz(t);
    constexpr int ALPHA = 256;
    vi p(n), c(n), cnt(max(ALPHA, n), 0);

    rep(i, 0, n) ++cnt[static_cast<unsigned char>(t[i])];
    rep(i, 1, ALPHA) cnt[i] += cnt[i - 1];
    rep(i, 0, n) p[--cnt[static_cast<unsigned char>(t[i])]] = i;

    c[p[0]] = 0;
    int classes = 1;
    rep(i, 1, n) {
        if (t[p[i]] != t[p[i - 1]]) ++classes;
        c[p[i]] = classes - 1;
    }

    vi pn(n), cn(n);
    for (int h = 1; h < n && classes < n; h <<= 1) {
        rep(i, 0, n) {
            pn[i] = p[i] - h;
            if (pn[i] < 0) pn[i] += n;
        }
        fill(cnt.begin(), cnt.begin() + classes, 0);
        rep(i, 0, n) ++cnt[c[pn[i]]];
        rep(i, 1, classes) cnt[i] += cnt[i - 1];
        per(i, n - 1, 0) p[--cnt[c[pn[i]]]] = pn[i];

        cn[p[0]] = 0;
        classes = 1;
        rep(i, 1, n) {
            pair<int, int> cur = {c[p[i]], c[(p[i] + h) % n]};
            pair<int, int> prv = {c[p[i - 1]], c[(p[i - 1] + h) % n]};
            if (cur != prv) ++classes;
            cn[p[i]] = classes - 1;
        }
        c.swap(cn);
    }

    p.erase(p.begin());
    return p;
}

vi buildLCP(const string &s, const vi &sa) {
    int n = sz(s);
    vi rnk(n, 0);
    rep(i, 0, n) rnk[sa[i]] = i;
    vi lcp(max(0, n - 1), 0);
    int k = 0;
    rep(i, 0, n) {
        if (rnk[i] == n - 1) {
            k = 0;
            continue;
        }
        int j = sa[rnk[i] + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
        lcp[rnk[i]] = k;
        if (k > 0) --k;
    }
    return lcp;
}

int main() {
    fastio;
    string s;
    ll k;
    cin >> s >> k;

    int n = sz(s);
    vi sa = buildSA(s);
    vi lcp = buildLCP(s, sa);

    rep(i, 0, n) {
        int prevLcp = (i == 0 ? 0 : lcp[i - 1]);
        ll cnt = (n - sa[i]) - prevLcp;
        if (k <= cnt) {
            cout << s.substr(sa[i], prevLcp + int(k)) << '\n';
            return 0;
        }
        k -= cnt;
    }

    return 0;
}
