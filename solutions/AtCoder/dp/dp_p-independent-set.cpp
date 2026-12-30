// Independent Set
// https://atcoder.jp/contests/dp/tasks/dp_p

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vll vector<vl>

const ll MOD = 1e9 + 7;
const ll N = 2e5 + 5;
vector<vector<ll>> adj(N);
vll DP(N, vl(2,0));

void dfs(ll vertex, ll parent){
    DP[vertex][0] = 1;
    DP[vertex][1] = 1;
    for(ll child : adj[vertex]){
        if(child == parent) continue;
        dfs(child, vertex);
        DP[vertex][0] *= (DP[child][0]%MOD + DP[child][1]%MOD)%MOD;
        DP[vertex][0] = (DP[vertex][0]%MOD);
        DP[vertex][1] *= DP[child][0]%MOD;
        DP[vertex][1] = (DP[vertex][1])%MOD;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    for(int i = 0; i < n - 1; i++){
        ll ver; ll nei; cin >>  ver >> nei;
        adj[ver].push_back(nei);
        adj[nei].push_back(ver);
    }
    if(adj[1].size()== 0){
        cout << 2 << "\n";
        return 0;
    }
    dfs(1,0);
    cout << (DP[1][0]%MOD + DP[1][1]%MOD)%MOD << "\n";
}
