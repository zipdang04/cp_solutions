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

#define MAX 1000001
#define MOD 1000000007

int nA, nB;
string A, B;
ll gA[MAX], gB[MAX], sA[MAX], sB[MAX]; 
void buildG(ll *g, ll *sum, int n, string &s) {
    sum[n+2] = 0;
    sum[n+1] = (g[n+1] = 1);
    REV(i, n, 1) {
        if (s[i] == '0') g[i] = g[i+1];
        else g[i] = sum[i+1];
        sum[i] = (g[i] + sum[i+1]) % MOD;
    }
}

ll gAsB[MAX], gAgB[MAX], diff[MAX];
void buildSum() {
    int n = max(nA, nB);
    
    diff[n+1] = n+1;
    REV(i, n, 1) diff[i] = (i > nA or i > nB) ? i : (
        (A[i] != B[i]) ? i : diff[i+1]
    );

    gAgB[n+2] = 0;
    FOR(i, 1, n+1) gAgB[i] = gA[i] * gB[i] % MOD;
    REV(i, n+1, 1) (gAgB[i] += gAgB[i+1]) %= MOD;
    
    gAsB[n+2] = 0;
    FOR(i, 1, n+1) gAsB[i] = gA[i] * sB[i+1] % MOD;
    REV(i, n+1, 1) (gAsB[i] += gAsB[i+1]) %= MOD;
}

ll f[MAX], sumF[MAX];
ll dp(const int i) {
    if (f[i] >= 0) return f[i];
    if (i > nA and i > nB) return f[i] = 1;
    if (i > nA) return f[i] = gB[i];
    if (i > nB) return f[i] = 0;
    if (A[i] == B[i] and A[i] == '0') return f[i] = f[i+1];
    if (B[i] == '0') return f[i] = 0;
    if (A[i] == '0') return f[i] = gA[i+1] * gB[i] % MOD;

    ll answer = 0;

    // phase 1
    answer += gAsB[i+1] + MOD - gAsB[nA+1 + 1];
    // phase 2
    int d = diff[i];
    answer += sumF[i+1] + MOD - sumF[d + 1];
    if (d <= max(nA, nB) and A[d] < B[d])
        answer += gAgB[d+1];
    answer %= MOD;

    return f[i] = answer;
}

void clear();
main()
{
    ios_base::sync_with_stdio(0); cin.tie(0);
    int tests; cin >> tests;
    memset(f, -0x3f, sizeof(f));
    FOR(_, 1, tests) {
        cin >> A >> B;
        nA = A.length(), nB = B.length();
        A = " " + A, B = " " + B;

        buildG(gA, sA, nA, A);
        buildG(gB, sB, nB, B);
        buildSum();

        // cerr << "gA: "; 
        // FOR(i, 1, nA+1) cerr << i << "." << gA[i] << " \n"[i == nA+1];
        // cerr << "gB: "; 
        // FOR(i, 1, nB+1) cerr << i << "." << gB[i] << " \n"[i == nB+1];
        
        int n = max(nA, nB);
        
        // cerr << "gAgB: ";
        // FOR(i, 1, n+1) cerr << i << "." << gAgB[i] - gAgB[i+1] << " \n"[i == n+1];
        // cerr << "gAsB: ";
        // FOR(i, 1, n+1) cerr << i << "." << gAsB[i] - gAsB[i+1] << " \n"[i == n+1];

        sumF[n+2] = 0;
        sumF[n+1] = f[n+1] = 1;
        REV(i, n, 1) {
            dp(i);
            sumF[i] = (sumF[i+1] + f[i]) % MOD;
        }
        // FOR(i, 1, n) cerr << f[i] << " \n"[i == n];

        ll answer = f[1];
        if (A == B) answer = (answer + MOD - gA[1]) % MOD;
        cout << answer << '\n';
        
        
        clear();
    }
}

void clear() {
    int n = max(nA, nB);
    fill(gA, gA + n + 5, 0);
    fill(gB, gB + n + 5, 0);
    fill(sA, sA + n + 5, 0);
    fill(sB, sB + n + 5, 0);
    fill(gAgB, gAgB + n + 5, 0);
    fill(gAsB, gAsB + n + 5, 0);
    fill(f, f + n + 5, -1);
    fill(sumF, sumF + n + 5, 0);
    fill(diff, diff + n + 5, 0);
}