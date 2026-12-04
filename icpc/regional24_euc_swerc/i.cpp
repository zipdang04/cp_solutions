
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

#define MAX 100005
#define MOD ???

vector<int> a[MAX];
vector<int> par[MAX];
void clear();
bool b[MAX];
vector<int> topo;
queue<int> q;
void dfs(int u){
    if(b[u]) return;
    b[u] = 1;
    for(int v : a[u]){
        dfs(v);
    }
    topo.push_back(u);
}
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    int n;
    cin>>n;
    
    for(int i=1;i<=n;i++){
        int m;
        cin>>m;
        for(int j=0;j<m;j++){
            int x;
            cin>>x;
            a[i].push_back(x);
            par[x].push_back(i);
        }
    }
    for(int i=1;i<=n;i++){
        if(!b[i]){
            dfs(i);
        }
    }
    //cerr<<n<<' '<<topo.size()<<'\n';
    vector<int> dp(n+1);
    for(int i=n-1;i>=0;i--){
        int x = topo[i];
        for(int v : a[x]){
            //cerr<<x<<' '<<v<<'\n';
            dp[v] = max(dp[v],dp[x] + 1);
        }
        if(dp[x] == n-1){
            cout<<1;
            return 0;
        }
    }
    //for(int i=1;i<=n;i++) cerr<<i<<'|'<<dp[i]<<'\n';
    cout<<0;
    return 0;
}
void clear() {
    // 
}