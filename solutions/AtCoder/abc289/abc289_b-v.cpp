// V
// https://atcoder.jp/contests/abc289/tasks/abc289_b

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vb vector<bool>
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()

const ll N = 2e5 + 5;
vector<vector<ll>> adj(N);

void dfs(ll n, vector<bool>& visited, vl & sans){
    visited[n] = true;
    for(ll neighbor : adj[n]){
        if(visited[neighbor]) continue;
        else dfs(neighbor, visited, sans);
    }
    sans.push_back(n);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; ll m; cin >> n >> m;
    for(int i = 0; i < m; i++){
        ll v; cin >> v;
        adj[v].push_back(v+1);
        adj[v+1].push_back(v);
    }
    vl ans;
    vb visited(n+1, false);
    for(int i = 1; i <= n; i++){
        if(visited[i]) continue;
        vl sans;
        dfs(i, visited, sans);
        sort(rall(sans));
        ans.insert(ans.end(), all(sans));
    }
    for(ll element : ans){
        cout << element << " ";
    }
}
