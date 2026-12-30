// Passing（★5）
// https://atcoder.jp/contests/typical90/tasks/typical90_m

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define pll pair<ll, ll>

const ll N = 2e5 + 5;
vector<vector<pll>> adj(N);

vl dijkstra(int src) {
    vl dist(N, LLONG_MAX);
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    pq.push({0, src});
    dist[src] = 0;
    while (!pq.empty()) {
        long long d = pq.top().first;
        long long u = pq.top().second;
        pq.pop();
        if (d > dist[u]) continue;
        for (auto& neighbor : adj[u]) {
            long long v = neighbor.first;
            long long weight = neighbor.second;
            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll vertices, edges; cin >> vertices >> edges;
    for(int i = 0 ; i < edges; i++){
        ll v, n, w; cin >> v >> n >> w;
        adj[v].push_back({n,w});
        adj[n].push_back({v,w});
    }
    vl dist_before = dijkstra(1);
    vl dist_after = dijkstra(vertices);
    for(int k = 1; k <= vertices; k++){
        if(k == 1 || k == vertices){
            cout << dist_before[vertices] << "\n";
        }
        else{
            ll dist_b = dist_before[k];
            ll dist_a = dist_after[k];
            cout << dist_b + dist_a << "\n";
        }
    }
}
