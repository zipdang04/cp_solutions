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

#define MAX 1005
#define MOD ???

bool mat[MAX][MAX];
int n, m;
pii es[MAX*MAX];

struct DSU {
    inline static int dsu[MAX], val[MAX], oke[MAX], cntOke, scc;
    void init(int n) {
        fill(dsu, dsu + n + 1, -1);
        fill(val, val + n + 1, 0);
        fill(oke, oke + n + 1, true);
        cntOke = scc = n;
    }
    int par(int u) {
        return (dsu[u] < 0) ? u : (dsu[u] = par(dsu[u]));
    }
    bool join(int u, int v) {
        // cerr << "join " << u << ' ' << v << " => ";
        u = par(u), v = par(v);
        // cerr << u << ' ' << v << '\n';
        if (u == v) return false;
        if (-dsu[u] < -dsu[v]) swap(u, v);
        scc--; cntOke -= check(v);
        
        dsu[u] += dsu[v]; dsu[v] = u;
        val[u] += val[v]; val[v] = 0, oke[v] = false;
        check(u);
        return true;
    }
    void add(int u, int value) {
        u = par(u);
        val[u] += value;
        check(u);
    }
    bool check(int u) {
        cntOke -= oke[u];
        u = par(u);
        int sz = -dsu[u], m = val[u];
        cntOke += (oke[u] = (m == sz * (sz-1) / 2));
        // cerr << "check " << u << '|' << sz << ' ' << m << "=>" << oke[u] << '\n';
        return oke[u];
    }
} dsu;

bool ans[MAX*MAX];

void clear();
main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    memset(mat, true, sizeof(mat));

    cin >> n >> m;
    FOR(i, 1, m) {
        int u, v; cin >> u >> v;
        es[i] = {u, v}; mat[u][v] = mat[v][u] = false;
    }
    // FOR(i, 1, n) FOR(j, 1, m) cerr << mat[i][j] << " \n"[j == m];

    dsu.init(n);
    // FOR(i, 1, n) cerr << dsu.dsu[i] << " \n"[i == n];
    // FOR(i, 1, n) cerr << dsu.val[i] << " \n"[i == n];
    // FOR(i, 1, n) cerr << dsu.oke[i] << " \n"[i == n];
    
    FOR(i, 1, n) FOR(j, i+1, n) 
        if (mat[i][j]) {
            // cerr << "add: " << i << ' ' << j << '\n';
            dsu.join(i, j);
            dsu.add(i, 1);
        }
    
    // cerr << "init: oke" << dsu.cntOke << "scc" << dsu.scc << " \n";
    // FOR(i, 1, n) cerr << dsu.dsu[i] << " \n"[i == n];
    // FOR(i, 1, n) cerr << dsu.val[i] << " \n"[i == n];
    // FOR(i, 1, n) cerr << dsu.oke[i] << " \n"[i == n];
    REV(i, m, 1) {
        ans[i] = dsu.cntOke == dsu.scc;
        // cerr << "ans " << i << ' ' << ans[i] << '\n';

        auto [u, v] = es[i];
        dsu.join(u, v);
        dsu.add(u, 1);

        // cerr << "i: " << i << '|' << u << ' ' << v << '|' << "oke" << dsu.cntOke << "scc" << dsu.scc << '\n';
        // FOR(i, 1, n) cerr << dsu.dsu[i] << " \n"[i == n];
        // FOR(i, 1, n) cerr << dsu.val[i] << " \n"[i == n];
        // FOR(i, 1, n) cerr << dsu.oke[i] << " \n"[i == n];
    }
    FOR(i, 1, m) cout << (ans[i] ? "Yes\n" : "No\n");
}
void clear() {
    // 
}