#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef long double ld;
typedef pair<int, int> pii;
typedef pair<ll, ll> pll;
#define fi first
#define se second

template <class T1, class T2> bool minimize(T1 &a, T2 b) {
    return (b < a) ? (a=b, true) : false;
}
template <class T1, class T2> bool maximize(T1 &a, T2 b) {
    return (b > a) ? (a=b, true) : false;
}

#define FOR(i, a, b) for (auto i = (a); i <= (b); i++)
#define REV(i, a, b) for (auto i = (a); i >= (b); i--)

#define MAX ???
#define MOD ???

int n;
map<int, set<int>> rows;
vector<int> allX; int cntX;
set<int> x_maxY;

vector<pii> answer;
void ANSWER() {
    // assert(((int)answer.size() < 3*n));
    cout << answer.size() << '\n';
    for (auto [x, y]: answer) cout << x << ' ' << y << '\n';
    exit(0);
}

void clear();
int main() {
    ios_base::sync_with_stdio(false); cin.tie(nullptr);
    cin >> n;
    int maxY = 0, maxX = 0, minX = INT_MAX;
    FOR(i, 1, n) {
        int x, y; cin >> x >> y;
        rows[x].insert(y); 
        maximize(maxY, y);
        maximize(maxX, x);
        minimize(minX, x);
    }

    if (maxY == 1) {
        for (auto [x, ys]: rows) {
            for (auto y: ys) answer.push_back({x, y});
        }
        answer.push_back({1, 2});
        ANSWER(); // return 0;
    }
    if (minX == maxX) {
        int x = minX;
        int othX = (x > 1) ? (x - 1) : 2;
        for (int y: rows[x]) answer.push_back({x, y});
        answer.push_back({othX, 1});
        ANSWER(); // return 0;
    }

    // for (auto [x, _]: rows) allX.push_back(x);
    // for (auto [x, _]: rows) sort(rows[x].begin(), rows[x].end());
    
    // int maxY = 0;
    // for (auto [x, v]: rows) maximize(maxY, *v.rbegin());
    x_maxY = {minX, maxX};

    vector<int> addX;
    for (auto [x, _]: rows) {
        if (*rows[x].rbegin() == maxY) {
            rows[x].erase(maxY);
            x_maxY.insert(x);
        }

        if (x != maxX and rows.find(x+1) == rows.end()) 
            addX.push_back(x+1);
        if (x == maxX and rows.find(x-1) == rows.end())
            addX.push_back(x-1);
    }
    for (int newX: addX) rows[newX] = {};

    for (auto [x, _]: rows) {
        if (x == minX or x == maxX) continue;
        if (rows[x].find(maxY-1) == rows[x].end())
            rows[x].insert(maxY-1);
    }

    for (auto [x, _ys]: rows) {
        vector<int> ys(_ys.begin(), _ys.end());
        if (x < maxX)
            reverse(ys.begin(), ys.end());
        for (auto y: ys) answer.push_back({x, y});
    }

    vector<int> xs(x_maxY.begin(), x_maxY.end());
    reverse(xs.begin(), xs.end());
    // for (auto it = x_maxY.rbegin(); it < x_maxY.rend(); it++)
    for (int x: xs) answer.push_back({x, maxY});
    ANSWER();

}
void clear() {
    // 
}