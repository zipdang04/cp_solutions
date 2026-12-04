#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vl;
#define all(v) v.begin(), v.end()
#define fi first
#define se second

template<class T1, class T2> bool minimize(T1 &a, T2 b) {
    return (b < a) ? (a = b, true) : false;
}
template<class T1, class T2> bool maximize(T1 &a, T2 b) {
    return (b > a) ? (a = b, true) : false;
}

#define FOR(i, a, b) for (auto i = (a); i <= (b); i++) 
#define REV(i, a, b) for (auto i = (a); i >= (b); i--)

#define log2(num) (63 - __builtin_clzll(num))

#define MOD ???

struct Point {
    typedef Point P;
    ld x, y;

    Point(ld x, ld y): x(x), y(y) {}
    Point(): Point(0, 0) {}

    P operator+ (P p) const {return {x + p.x, y + p.y};}
    P operator- (P p) const {return {x - p.x, y - p.y};}
    P operator* (ld d) const {return {x * d, y * d};}
    P operator/ (ld d) const {return {x / d, y / d};}
    ld dist2() const {return x*x + y*y;}
    ld dist() const {return sqrt(dist2());}
    double angle() const {return atan2(y, x);}
    P rotate(double t) const {
        return {
            x * cos(t) - y * sin(t),
            x * sin(t) + y * cos(t)
        };
    }
    P unit() const {return *this / dist();}
    friend ostream& operator << (ostream& o, P p) {
        return o << "(" << p.x << ',' << p.y << ')';
    }
};

#define MAX 67

const ld LENGTH = 10000;
const ld PI = acos(ld(-1));
const ld eps = 1e-9;
const int n = MAX;
Point p[MAX];
void init() {
    Point v(0, LENGTH);
    const ld ang = 2 * PI / ld(n);
    p[0] = {0, 0};
    FOR(i, 1, n-1) {
        p[i] = p[i-1] + v;
        v = v.rotate(ang);
        // cerr << v.x << ' ' << v.y << '|' << v.dist() << '\n';
    }
    // FOR(i, 0, n-1) cerr << '(' << p[i].x << ',' << p[i].y << ')' << " \n"[i == n-1];
    
    Point last = p[n-1];
    // cerr << last.x << ' ' << last.y << '|' << last.dist() << '\n';
    if (abs(last.dist() - LENGTH) > eps) {
        // cerr << "failed to make a 67-gon\n";
        exit(1);
    }
}

Point extendB(Point a, Point b, ld add) {
    ld length = (b-a).dist() + add;
    // cerr << a << ' ' << b << ' ' << add << '|' << length << '\n';
    return a + (b-a).unit() * length;
}
void process() {
    FOR(i, 0, n-1) {
        int l = (i+n-1)%n;
        int j = (i+1) % n;
        int r = (i+2) % n;
        // cerr << l << ' ' << i << ' ' << j << ' ' << r << '\n';

        // cerr << "old: " << p[i] << ' ' << p[j] << '\n';
        int d = i;
        p[i] = extendB(p[l], p[i], d);
        p[j] = extendB(p[r], p[j], d);
        // cerr << "new: " << p[i] << ' ' << p[j] << '\n';
    }
}

bool check() {
    ld need = 2* PI / ld(n);
    ld all[MAX];
    FOR(i, 0, n-1) {
        int j = (i + 1) % n;
        all[i] = (p[j] - p[i]).dist();
    }

    FOR(i, 0, n-1) {
        int l = (i + n-1) % n, r = (i+1) % n;
        Point p1 = p[i] - p[l], p2 = p[r] - p[i];
        ld ang = p2.angle() - p1.angle();
        // cerr << ang << ' ' << need << '\n';
    }

    sort(all, all + n);
    FOR(i, 1, n-1) if (all[i] - all[i-1] < eps) return false;
    return true;
}

ld scale(ld value, ld oldL, ld oldR, ld newL, ld newR) {
    return newL + (value - oldL) / (oldR - oldL) * (newR - newL);
}

void scale() {
    ld oldMi = min(p[0].x, p[0].y), oldMa = max(p[0].x, p[0].y);
    FOR(i, 0, n-1) 
        minimize(oldMi, p[i].x),
        minimize(oldMi, p[i].y),
        maximize(oldMa, p[i].x),
        maximize(oldMa, p[i].y);
    
    const ld newMi = -MAX, newMa = MAX;
    FOR(i, 0, n-1) {
        p[i].x = scale(p[i].x, oldMi, oldMa, newMi, newMa);
        p[i].y = scale(p[i].y, oldMi, oldMa, newMi, newMa);
    }


}
void clear();
main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    cout << fixed << setprecision(7);
    while (true) {
        init();

        process();
        bool oke = check();
        if (oke) break;
    }
    scale();
    FOR(i, 0, n-1) cout << p[i].x << ' ' << p[i].y << '\n';
}
void clear() {
    // 
}