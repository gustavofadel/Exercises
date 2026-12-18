#include <bits/stdc++.h>
using namespace std;

#define fastio ios::sync_with_stdio(false); cin.tie(nullptr)
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define all(x) (x).begin(), (x).end()
#define pb push_back
#define sz(x) (int)(x).size()
using ll = long long;
using vi = vector<int>;
using vll = vector<ll>;

struct Seg {
    ll sx, sy, ex, ey, len;
    bool horiz;
};

struct BIT {
    int n;
    vi tree;

    BIT(int n) : n(n), tree(n + 2, 0) {}

    void add(int i, int v) {
        for (; i <= n; i += i & -i) tree[i] += v;
    }

    int sum(int i) const {
        int s = 0;
        for (; i > 0; i -= i & -i) s += tree[i];
        return s;
    }

    int range(int l, int r) const {
        return sum(r) - sum(l - 1);
    }
};

struct LineSeg {
    ll fixed, l, r;
    bool operator<(const LineSeg &o) const {
        return tie(fixed, l, r) < tie(o.fixed, o.l, o.r);
    }
};

struct SweepEvent {
    ll x;
    int type, y1, y2;
    bool operator<(const SweepEvent &o) const {
        return tie(x, type) < tie(o.x, o.type);
    }
};

inline bool isOpposite(char a, char b) {
    return (a == 'U' && b == 'D') || (a == 'D' && b == 'U') ||
           (a == 'L' && b == 'R') || (a == 'R' && b == 'L');
}

bool hasIntersection(const vector<Seg> &segs, int k) {
    vector<LineSeg> hs, vs;
    hs.reserve(k);
    vs.reserve(k);
    vll ys;
    ys.reserve(2 * k);

    rep(i, 0, k) {
        const auto &s = segs[i];
        if (s.horiz) {
            hs.pb({s.sy, min(s.sx, s.ex), max(s.sx, s.ex)});
            ys.pb(s.sy);
        } else {
            ll y1 = min(s.sy, s.ey), y2 = max(s.sy, s.ey);
            vs.pb({s.sx, y1, y2});
            ys.pb(y1);
            ys.pb(y2);
        }
    }

    sort(all(hs));
    rep(i, 1, sz(hs)) {
        if (hs[i].fixed == hs[i - 1].fixed && hs[i].l <= hs[i - 1].r) return true;
    }

    sort(all(vs));
    rep(i, 1, sz(vs)) {
        if (vs[i].fixed == vs[i - 1].fixed && vs[i].l <= vs[i - 1].r) return true;
    }

    sort(all(ys));
    ys.erase(unique(all(ys)), ys.end());
    auto getY = [&](ll y) {
        return int(lower_bound(all(ys), y) - ys.begin()) + 1;
    };

    vector<SweepEvent> events;
    events.reserve(2 * sz(hs) + sz(vs));
    for (const auto &h : hs) {
        int yi = getY(h.fixed);
        events.pb({h.l, 0, yi, 0});
        events.pb({h.r, 2, yi, 0});
    }
    for (const auto &v : vs) {
        events.pb({v.fixed, 1, getY(v.l), getY(v.r)});
    }

    sort(all(events));
    BIT bit(sz(ys));
    ll totalInter = 0;

    for (const auto &ev : events) {
        if (ev.type == 0) bit.add(ev.y1, 1);
        else if (ev.type == 2) bit.add(ev.y1, -1);
        else {
            totalInter += bit.range(ev.y1, ev.y2);
            if (totalInter > k - 1) return true;
        }
    }

    return totalInter > k - 1;
}

ll intersectDist(const Seg &cur, const Seg &old) {
    if (cur.horiz) {
        ll lo = min(cur.sx, cur.ex), hi = max(cur.sx, cur.ex);
        if (!old.horiz) {
            ll oy1 = min(old.sy, old.ey), oy2 = max(old.sy, old.ey);
            if (lo <= old.sx && old.sx <= hi && oy1 <= cur.sy && cur.sy <= oy2) {
                return abs(old.sx - cur.sx);
            }
        } else if (old.sy == cur.sy) {
            ll ol = min(old.sx, old.ex), orr = max(old.sx, old.ex);
            ll l = max(lo, ol), r = min(hi, orr);
            if (l <= r) return min(abs(l - cur.sx), abs(r - cur.sx));
        }
    } else {
        ll lo = min(cur.sy, cur.ey), hi = max(cur.sy, cur.ey);
        if (old.horiz) {
            ll ox1 = min(old.sx, old.ex), ox2 = max(old.sx, old.ex);
            if (lo <= old.sy && old.sy <= hi && ox1 <= cur.sx && cur.sx <= ox2) {
                return abs(old.sy - cur.sy);
            }
        } else if (old.sx == cur.sx) {
            ll ol = min(old.sy, old.ey), orr = max(old.sy, old.ey);
            ll l = max(lo, ol), r = min(hi, orr);
            if (l <= r) return min(abs(l - cur.sy), abs(r - cur.sy));
        }
    }
    return LLONG_MAX;
}

int main() {
    fastio;
    int n;
    cin >> n;

    vector<Seg> segs;
    segs.reserve(n);
    ll curX = 0, curY = 0;
    char prevDir = 0;

    rep(i, 0, n) {
        char d;
        ll dist;
        cin >> d >> dist;
        ll dx = (d == 'R') - (d == 'L');
        ll dy = (d == 'U') - (d == 'D');
        if (d == prevDir) {
            auto &s = segs.back();
            s.ex += dx * dist;
            s.ey += dy * dist;
            s.len += dist;
            curX = s.ex;
            curY = s.ey;
        } else if (prevDir != 0 && isOpposite(prevDir, d)) {
            break;
        } else {
            ll nx = curX + dx * dist;
            ll ny = curY + dy * dist;
            segs.pb({curX, curY, nx, ny, dist, (d == 'L' || d == 'R')});
            curX = nx;
            curY = ny;
            prevDir = d;
        }
    }

    int m = sz(segs);
    int firstHit = -1;
    if (m >= 3 && hasIntersection(segs, m)) {
        int lo = 3, hi = m;
        while (lo < hi) {
            int mid = (lo + hi) >> 1;
            if (hasIntersection(segs, mid)) hi = mid;
            else lo = mid + 1;
        }
        firstHit = lo;
    }

    if (firstHit == -1) {
        ll ans = 0;
        for (const auto &s : segs) ans += s.len;
        cout << ans << '\n';
        return 0;
    }

    ll ans = 0;
    rep(i, 0, firstHit - 1) ans += segs[i].len;

    ll bestExtra = LLONG_MAX;
    const auto &hitSeg = segs[firstHit - 1];
    rep(j, 0, firstHit - 2) {
        bestExtra = min(bestExtra, intersectDist(hitSeg, segs[j]));
    }

    cout << ans + bestExtra << '\n';
    return 0;
}
