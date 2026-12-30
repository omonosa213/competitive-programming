// Expensive Expense
// https://atcoder.jp/contests/abc222/tasks/abc222_f

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define pll pair<ll, ll>
#define all(x) x.begin(), x.end()

const ll N = 2e6 + 5;
vector<vector<pll>> adj(N);

ll bfs(ll node, vl & dist){

    fill(all(dist), -1);
    ll farthest_node = node;
    dist[node] = 0;
    queue<ll> q;
    q.push(node);

    while(!q.empty()){
        ll u = q.front();
        q.pop();

        if(dist[u] > dist[farthest_node]){
            farthest_node = u;
        }

        for(auto &[neighbor, weight] : adj[u]){
            if(dist[neighbor] == -1){
                dist[neighbor] = dist[u] + weight;
                q.push(neighbor);
            }
        }
    }
    return farthest_node;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    for(int i = 0 ; i < n-1; i++){
        ll a, b, v; cin >> a >> b >> v;
        adj[a].push_back({b, v});
        adj[b].push_back({a,v});
    }
    vl dd;
    for(int u = 1; u<= n; u++){
        ll d; cin >> d;
        dd.push_back(d);
        adj[u].push_back({n + u, d});
        adj[n+u].push_back({u,d});
    }
    vl dist(2*n + 1); vl distA(2*n+1); vl distB(2*n + 1);
    ll A = bfs(1, dist);
    ll B = bfs(A, distA);
    bfs(B, distB);
    for(int i = 1; i <= n; i++){
        if(i == (A-n)){
            cout << distB[i] << "\n";
        }
        else if(i == (B-n)){
            cout << distA[i] << "\n";
        }
        else{
            cout << max(distA[i], distB[i]) << "\n";
        }
    }
}
