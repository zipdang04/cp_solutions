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

template<class T1, class T2> void minimize(T1 &a, T2 b) {
    return (b < a) ? (a = b, true) : false;
}
template<class T1, class T2> void maximize(T1 &a, T2 b) {
    return (b > a) ? (a = b, true) : false;
}

#define FOR(i, a, b) for (auto i = (a); i <= (b); i++)
#define REV(i, a, b) for (auto i = (a); i >= (b); i--)

#define MAX 1'000'005
#define MOD 

int n, a, b;
int u[MAX], d[MAX], m[MAX];

struct Fenwick {
    inline static int bit[MAX];
    void init() {memset(bit, 0, sizeof(bit));}
    int get(int idx) {
        int ans = 0;
        for (; idx; idx -= idx & -idx)
            ans += bit[idx];
        return ans;
    }
    void upd(int idx, int v) {
        for (; idx < MAX; idx += idx & -idx)
            bit[idx] += v;
    }
} fw;

int p[MAX], newB[MAX];
ll inv(const int *a, const int *b) {
    // cerr << a << ' ' << b << '\n';
    FOR(i, 1, n) p[a[i]] = i;
    FOR(i, 1, n) newB[i] = p[b[i]];

    fw.init();
    ll answer = 0;
    FOR(i, 1, n) {
        answer += i-1 - fw.get(newB[i]);
        fw.upd(newB[i], 1);
    }
    return answer;
}

void clear();
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n >> a >> b;
    FOR(i, 1, n) cin >> u[i];
    FOR(i, 1, n) cin >> d[i];
    if (a + b >= 0) {
        if (a < b) FOR(i, 1, n) m[i] = d[i];
        else FOR(i, 1, n) m[i] = u[i];
    } else {
        if (a < b) FOR(i, 1, n) m[i] = u[i];
        else FOR(i, 1, n) m[i] = d[i];
        reverse(m+1, m+1+n);
    }
    // FOR(i, 1, n) cerr << m[i] << " \n"[i == n];

    cout << inv(u, m) * a + inv(m, d) * b;
}
void clear() {
    //
}