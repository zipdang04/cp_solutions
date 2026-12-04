#include <bits/stdc++.h>
using namespace std;
/*
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;
*/

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
template <class T> using PQMax = priority_queue<T>;
template <class T> using PQMin = priority_queue<T, vector<T>, greater<T>>;
template <class T1, class T2>
bool maximize(T1 &a, T2 b){
    return (b > a) ? (a = b, true) : false;
}
template <class T1, class T2>
bool minimize(T1 &a, T2 b){
    return (b < a) ? (a = b, true) : false;
}
template <class T>
void read(T &number)
{
    bool negative = false;
    register int c;
    number = 0;
    c = getchar();
    while (c != '-' && !isalnum(c)) c = getchar();
    if (c=='-'){
        negative = true;
        c = getchar();
    }
    for (; (c>47 && c<58); c=getchar())
        number = number *10 + c - 48;
    if (negative)
        number *= -1;
}
template <class T, class ...Ts>
void read(T &a, Ts& ... args){
    read(a);
    read(args...);
}

/*
struct Node
{
    int node, len;
    Node() {node = len = 0;}
    Node(int node, int len) {this -> node = node, this -> len = len;}
};
typedef vector<Node> vg;
*/

#define fi first
#define se second

#define FOR(i, a, b) for(auto i = (a); i <= (b); i++)
#define REV(i, b, a) for(auto i = (b); i >= (a); i--)

#define testBit(n, bit) (((n) >> (bit)) & 1)
#define flipBit(n, bit) ((n) ^ (1ll << (bit)))
#define cntBit(n) __builtin_popcountll(n)
#define log2(n) (63 - __builtin_clzll(n))
#define CURRENT_TIMESTAMP chrono::steady_clock::now().time_since_epoch().count()
#define randomize mt19937_64 mt(CURRENT_TIMESTAMP)

#define MAX 200005
#define MOD 1000000007

#ifdef LOCAL
template<class T> const T &dbgv(const T &x){ return x; }
template<size_t N> string dbgv(const char(&s)[N]){ return {s, strnlen(s, N)}; }
#define dbg(...) [](auto &&...dbg_) {\
        ((cerr << dbgv(dbg_)), ...); \
    }(__VA_ARGS__)
#define dbgndl dbg('\n')
#else
#define dbg(...)
#define dbgndl
#endif

int n, a[MAX];
vector<int> graph[MAX];

int f[MAX][2], tr1[MAX];
void dp(int u, int p) {
    dbg("dp", ' ', u, ' ', p); dbgndl;
    int sz = 0;
    vector<pii> all;
    for (int v: graph[u]) if (v != p) {
        sz++; dp(v, u);

        int maxV = max(f[v][0], f[v][1]);
        f[u][0] += maxV;
        f[u][1] += maxV; all.push_back({maxV - f[v][0], v});
    }

    if (sz == 0) return;
    f[u][1]++;
    pii best = all[0];
    for (pii cur: all) best = min(best, cur);
    f[u][1] -= best.fi; tr1[u] = best.se;
}

int value[MAX], ori[MAX], ptr = 0;
void dfs(int u, int p, bool doPair) {
    dbg("dfs ", u, ' ', p, ' ' , doPair);dbgndl;
    int u2 = doPair ? tr1[u] : 0;
    if (u2) {
        ptr++; value[ptr] = a[u]; ori[ptr] = u;
        ptr++; value[ptr] = a[u2]; ori[ptr] = u2;
    }

    for (int v: graph[u]) if (v != p) {
        bool yes = v != u2;
        dfs(v, u, yes);
    }
}
void pairing() {
    bitset<MAX> used;
    dfs(1, 0, true);

    FOR(i, 1, ptr) used[ori[i]] = true;
    FOR(i, 1, n*2) if (not used[i]) {
        ptr++; value[ptr] = a[i]; ori[ptr] = i;
    }
    FOR(i, 1, n*2) dbg(value[i], " \n"[i == n*2]);
    FOR(i, 1, n*2) dbg(ori[i], " \n"[i == n*2]);
}

unordered_set<int> where[MAX];
bitset<MAX> used;
vector<pii> history;
void doSwap(const int u, const int v) {
    if (used[u] or used[v]) assert(false);
    dbg("doSwap", u, v, '\n'); 
    history.push_back({ori[u], ori[v]});
    used[u] = used[v] = true;
    
    where[value[u]].erase(u);
    where[value[v]].erase(v);
    swap(value[u], value[v]);
    where[value[u]].insert(u);
    where[value[v]].insert(v);
    dbg("done oke\n");
}
void init() {
    FOR(i, 1, n*2) where[value[i]].insert(i);
}
void process() {
    #define other(s, x) ((*s.begin() == x) ? *(++s.begin()) : *s.begin())
    init();
    for (int i = 1; i <= n * 2; i += 2) {
        if (value[i] == value[i+1]) continue;
        
        int pos = i;
        while (true) {
            int need = (pos % 2 == 1) ? (pos + 1) : (pos - 1);
            int oth = other(where[value[pos]], pos);
            dbg(pos, need, oth, '\n');
            if (oth == need) break;

            doSwap(need, oth);
            pos = oth;
        }
        // cerr << "out\n";
        
    }
}

void clear();
main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);
    int tests; cin >> tests;
    FOR(_,1, tests) {
        cin >> n;
        FOR(i, 1, n*2) cin >> a[i];
        FOR(i, 1, n*2-1) {
            int u, v; cin >> u >> v;
            graph[u].push_back(v);
            graph[v].push_back(u);
        }

        dp(1, 0);
        pairing();
        process();
        dbg("done\n");

        cout << history.size() << '\n';
        for (auto [i, j]: history) cout << i << ' ' << j << '\n';
        clear();
    }
}
void clear() {
    FOR(i, 1, n*2) a[i] = 0; 
    FOR(i, 1, n*2) graph[i].clear();
    FOR(i, 1, n*2) f[i][0] = f[i][1] = 0; 
    FOR(i, 1, n*2) tr1[i] = 0; 
    FOR(i, 1, n*2) value[i] = 0; 
    FOR(i, 1, n*2) ori[i] = 0; 
    ptr = 0;
    FOR(i, 1, n*2) where[i].clear();
    FOR(i, 1, n*2) used[i] = 0;
    history.clear();
}