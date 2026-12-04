#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
#define fi first
#define se second

template<class T1, class T2>
bool minimize(T1 &a, T2 b) {
    return (b < a) ? (a = b, true) : false; 
}
template<class T1, class T2>
bool maximize(T1 &a, T2 b) {
    return (b > a) ? (a = b, true) : false;
}

#define FOR(i, a, b) for (auto i = (a); i <= (b); i++)
#define REV(i, a, b) for (auto i = (a); i >= (b); i--)

#define log2(x) (63 - __builtin_clzll(x))

#define MAX 200'005

int n;
int a[MAX], b[MAX];

vector<pii> history;
void doSwap(int i, int j) {
    swap(a[i], b[j]);
    history.push_back({i, j});
}

// int cntVal[MAX], cntUp[MAX];
set<int> contain[MAX];
bool preprocess() {
    // FOR(i, 1, n) cntVal[a[i]]++, cntUp[a[i]]++;
    // FOR(i, 1, n) cntVal[b[i]]++;

    FOR(i, 1, n) {
        int up = a[i], down = b[i];
        if (up == down) continue;
        contain[up].insert(i);
        contain[down].insert(i);
    }
    // FOR(i, 0, n) cerr << contain[i].size() << '\n';

    FOR(i, 1, n) if ((int)contain[i].size() % 2 == 1)
        return false;
    return true;
}

bool vis[MAX];
pair<int, int> remove(int i) {
    const int u = a[i], d = b[i];
    vis[i] = true;
    contain[u].erase(i);
    contain[d].erase(i);
    return {u, d};
}
void loop(int i) {
    assert(not vis[i]);
    vector<int> all = {};
    int u = a[i], d = b[i];
    remove(i);

    // fake
    while (u != d) {
        int pos = *contain[d].begin();
        auto [newU, newD] = remove(pos);
        all.push_back(pos);
        
        if (d == newD) d = newU;
        else d = newD;
        swap(u, d);
    }
    // cerr << i << ": "; for (int j: all) cerr << j << ' '; cerr << '\n';

    // real
    u = a[i], d = b[i];
    for (int j: all) {
        auto [newU, newD] = tie(a[j], b[j]);
        if (d == newU) doSwap(j, j);
        doSwap(i, j);
        
        tie(u, d) = tie(a[j], b[j]);
        i = j;
    }
}


void process(int i) {
    remove(i);
    int u = a[i], d = b[i];
    int p1 = *contain[u].begin(), p2 = *contain[d].begin();
    int j = min(p1, p2);

    // cerr << i << ' ' << min(p1, p2) << '\n';
    if (p1 == p2) {
        int j = p1;
        contain[u].erase(j);
        contain[d].erase(j);
        if (a[i] != a[j]) doSwap(j, j);
        doSwap(i, j);
        return;
    }

    auto [newU, newD] = remove(j);
    if (u == newU or u == newD) {
        if (u == newU) doSwap(j, j);
        doSwap(i, i);
        doSwap(i, j);
    } else {
        if (d != newD) doSwap(j, j);
        doSwap(i, j);
    }

    // reAdd j
    if (a[j] != b[j])
        contain[a[j]].insert(j),
        contain[b[j]].insert(j);
}

void answer() {
    ll cost = 0, num = history.size();
    for (auto [i, j]: history) cost += abs(i-j);
    cout << cost << ' ' << num << '\n';
    for (auto [i, j]: history) cout << i << ' ' << j << '\n';
}

void clear();
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);

    int tests; cin >> tests;
    FOR(_, 1, tests) {
        cin >> n;
        FOR(i, 1, n) cin >> a[i];
        FOR(i, 1, n) cin >> b[i];

        if (preprocess() == false) goto FAIL;
        FOR(i, 1, n) if (a[i] != b[i])
            process(i);
        
        answer();
        goto DONE;
        FAIL:
            cout << "-1\n";
        DONE:
            clear();
    }
}
void clear() {
    history.clear();
    fill(vis, vis + n + 1, 0);
    FOR(i, 0, n) contain[i].clear();
}