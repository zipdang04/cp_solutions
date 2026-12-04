#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
typedef vector<int> vi;
typedef vector<ll> vl;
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

#define MAX 10005
#define MOD

struct Point {
    ll x, y;
    ll dist2() const {return x*x + y*y;}
    ld dist() const {return sqrt((ld)dist2());}
    ll cross(Point p) const {return x * p.y - y * p.x;}
    Point operator - (Point b) const {return {x-b.x, y-b.y};}
    ll cross(Point a, Point b) const {return (a-*this).cross(b-*this);}
    ll dot(Point p) const {return x * p.x + y * p.y;}
    string str() const { return "(" + to_string(x) + "," + to_string(y) + ")";}
};
bool operator == (Point a, Point b) {return a.x == b.x and a.y == b.y;}

// ll operator * (Point a, Point b) {
//     // cerr << a.str() << ' ' << b.str() << ' ' << a.x * b.y - a.y * b.x << '\n';
//     return a.cross(b);
// }
Point operator * (Point a, ll b) {return {a.x * b, a.y * b};}


ll s, d, n;
#define nxt(i) ((i)%s+1)
Point poly[MAX];
bool onSeg(Point s, Point e, Point p) {
    return p.cross(s, e) == 0 and (s-p).dot(e-p) <= 0;
}
bool inside(const Point p) {
    // cerr << "check inside " << p.str() << "?\n";
    int cnt = 0;
    FOR(i, 1, s) {
        int j = nxt(i);
        if (onSeg(poly[i], poly[j], p)) {
            // cerr << "inside\n";
            return true;
        }
        cnt ^= ((p.y < poly[i].y) - (p.y < poly[j].y))
                * p.cross(poly[i], poly[j]) > 0;
        // cerr << i << ' ' << (poly[i]-p).str() << ' ' << (poly[j] - p).str() << '\n';
        // if ((poly[i] - p) * (poly[j] - p) < 0) {
        //     cerr << "not inside\n";
        //     return false;
        // }
    }
    // cerr << (cnt ? "inside" : "not inside") << "\n";
    return cnt;
}
ld lineD(Point a, Point b, Point p) {
    return ld((b-a).cross(p-a)) / (b-a).dist();
}
ld dist(Point s, Point e, Point p) {
    if (s == e) return (p-s).dist();
    ll d = (e-s).dist2(), t = min(d, max(0ll, (p-s).dot(e-s)));
    return ((p-s)*d - (e-s)*t).dist() / ld(d);
}

#define INNER 0
#define BOUNDARY 1
#define OUTER 2
int process(Point p) {
    if (inside(p)) return INNER;
    // exact: squared segment distance <= d^2, all values fit in ll (coords <= 1e4)
    FOR(i, 1, s) {
        Point a = poly[i], b = poly[nxt(i)];
        ll t = (p-a).dot(b-a), L = (b-a).dist2();
        ll c = (b-a).cross(p-a);
        bool near = t <= 0 ? (p-a).dist2() <= d*d
                  : t >= L ? (p-b).dist2() <= d*d
                  : c*c <= d*d*L;
        if (near) return BOUNDARY;
    }
    return OUTER;
}

void clear();
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr); 
    cin >> s >> d;
    FOR(i, 1, s) cin >> poly[i].x >> poly[i].y;
    
    // FOR(i, 1, s) cerr << inside(poly[i]) << ".\n"[i == s];
    // cerr << inside({400, 400}) << '\n';
    // cerr << inside({0, 0}) << '\n';

    cin >> n;
    int cnt[3] = {};
    FOR(i, 1, n) {
        Point p; cin >> p.x >> p.y;
        int type = process(p);
        cnt[type]++;
    }
    FOR(i, 0, 2) cout << cnt[i] << " ";
}
void clear() {
    //
}