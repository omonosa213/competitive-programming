// Festival
// https://atcoder.jp/contests/abc322/tasks/abc322_c

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define all(x) x.begin(), x.end()

const ll N = 2e5 + 5;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll N, M; cin >> N >> M;
    vl search(M); for(ll & y : search) cin >> y;
    for(int i = 1; i <= N; i++){
        auto idx  = lower_bound(all(search), i);
        ll value = *idx;
        ll result = value - i;
        cout << result << "\n";
    }
}
