#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
#define fi first
#define se second

template <class T1, class T2> void minimize(T1 &a, T2 b) {
    return (b < a) ? (a=b, true) : false;
}
template <class T1, class T2> void maximize(T1 &a, T2 b) {
    return (b > a) ? (a=b, true) : false;
}

#define FOR(i, a, b) for (auto i = (a); i <= (b); i++)
#define REV(i, a, b) for (auto i = (a); i >= (b); i--)

#define MAX 200'005
#define MOD ???

inline const int oo = 1e9; 
int n;
ll a[MAX];

map<ll, int> tmp;
void compress() {
    FOR(i, 1, n) tmp[a[i]] = 1;

    int ptr = tmp.size();
    for (auto [key, _]: tmp) {
        tmp[key] = ptr--;
    }

    FOR(i, 1, n) a[i] = tmp[a[i]];
}

struct Fenwick {
    inline static int bit[MAX];
    function<int(int, int)> f;
    int initVal;

    void init(function<int(int, int)> f, int initVal) {
        this -> initVal = initVal;
        this -> f = f;
        fill(bit, bit + MAX, initVal);
    }
    void update(int idx, int val) {
        for (;idx < MAX; idx += idx & -idx) bit[idx] = f(bit[idx], val);
    }
    int get(int idx) {
        int ans = initVal;
        for(; idx; idx -= idx & -idx) ans = f(ans, bit[idx]);
        return ans; 
    }
} fw;

int l[MAX], r[MAX];

void clear();
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);

    cin >> n;
    FOR(i, 1, n) cin >> a[i];
    compress();

    fw.init([](int a, int b) -> int {return max(a, b);}, 0);
    FOR(i, 1, n) {
        l[i] = fw.get(a[i]-1);
        fw.update(a[i], i);
    }
    fw.init([](int a, int b) -> int {return min(a, b);}, oo);
    REV(i, n, 1) {
        r[i] = fw.get(a[i]-1);
        fw.update(a[i], i);
    }

    ll ans = 0;
    FOR(i, 1, n) {
        int cur = oo;
        if (l[i] != 0) cur = min(cur, i - l[i]);
        if (r[i] != oo) cur = min(cur, r[i] - i);
        // cerr << i << ' ' << l[i] << ' ' << r[i] << '\n';

        if (cur != oo) ans += cur;
    }

    cout << ans;
}
void clear() {
    // 
}