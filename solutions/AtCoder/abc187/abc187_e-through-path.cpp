// Through Path
// https://atcoder.jp/contests/abc187/tasks/abc187_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define f first
#define s second
#define pll pair<ll, ll>
#define vpll vector<pll>

const ll N = 2e5 + 5;

struct Tree {
    int n, LOG = 1, root = 1;
    vector<vector<pair<int, ll>>> g;
    bool unit = true;

    // rooted
    vector<int> parent, dep, sz, tin, tout, order;
    vector<ll> droot, pw;            // pw[v] = weight of edge (v, parent[v])
    vector<vector<int>> up;

    // diameter
    int A = 1, B = 1, c1 = -1, c2 = -1; ll D = 0, R = 0;
    vector<ll> dA, dB, ecc;
    vector<char> isEnd, onDiam;
    vector<int> cdep, branch;

    Tree(int n) : n(n), g(n + 1) {}
    void add(int u, int v, ll w = 1) { g[u].push_back({v, w}); g[v].push_back({u, w}); if (w != 1) unit = false; }

    // weighted distances from s (+ parent pointers); d[0] stays -1
    vector<ll> far(int s, vector<int>* par = nullptr) {
        vector<ll> d(n + 1, -1); if (par) par->assign(n + 1, -1);
        vector<int> st = {s}; d[s] = 0;
        while (!st.empty()) {
            int u = st.back(); st.pop_back();
            for (auto [v, w] : g[u]) if (d[v] < 0) { d[v] = d[u] + w; if (par) (*par)[v] = u; st.push_back(v); }
        }
        return d;
    }

    void build() {
        int N = n + 1;
        // ---------- rooted structure ----------
        parent.assign(N, -1); dep.assign(N, 0); droot.assign(N, 0); pw.assign(N, 0);
        order.clear(); order.reserve(n);
        vector<char> seen(N, 0); order.push_back(root); seen[root] = 1;
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (auto [v, w] : g[u]) if (!seen[v]) {
                seen[v] = 1; parent[v] = u; pw[v] = w; dep[v] = dep[u] + 1; droot[v] = droot[u] + w; order.push_back(v);
            }
        }
        sz.assign(N, 1); sz[0] = 0;
        for (int i = n - 1; i > 0; i--) sz[parent[order[i]]] += sz[order[i]];
        // Euler times (iterative DFS)
        tin.assign(N, 0); tout.assign(N, 0);
        { int timer = 0; vector<int> st = {root}; tin[root] = timer++;
          vector<int> it(N, 0);
          while (!st.empty()) {
              int u = st.back();
              if (it[u] < (int)g[u].size()) {
                  int v = g[u][it[u]++].first;
                  if (v != parent[u]) { tin[v] = timer++; st.push_back(v); }
              } else { tout[u] = timer++; st.pop_back(); }
          } }
        // binary lifting
        while ((1 << LOG) < N) LOG++;
        up.assign(LOG, vector<int>(N));
        for (int v = 0; v <= n; v++) up[0][v] = parent[v] < 0 ? v : parent[v];
        for (int k = 1; k < LOG; k++) for (int v = 0; v <= n; v++) up[k][v] = up[k-1][up[k-1][v]];

        // ---------- diameter ----------
        auto d0 = far(root);
        A = max_element(d0.begin(), d0.end()) - d0.begin();
        vector<int> parA; dA = far(A, &parA);
        B = max_element(dA.begin(), dA.end()) - dA.begin();
        D = dA[B]; dB = far(B);
        ecc.assign(N, 0); isEnd.assign(N, 0);
        for (int v = 1; v <= n; v++) { ecc[v] = max(dA[v], dB[v]); isEnd[v] = (ecc[v] == D); }

        // ---------- on some diameter: rerooting (two best arms sum to D) ----------
        vector<ll> d1(N, 0), d2(N, 0), upv(N, 0); vector<int> c1st(N, -1);
        for (int i = n - 1; i >= 0; i--) {
            int v = order[i];
            for (auto [c, w] : g[v]) if (c != parent[v]) {
                ll arm = d1[c] + w;
                if (arm > d1[v]) { d2[v] = d1[v]; d1[v] = arm; c1st[v] = c; } else if (arm > d2[v]) d2[v] = arm;
            }
        }
        for (int v : order) for (auto [c, w] : g[v]) if (c != parent[v]) {
            ll other = (c1st[v] == c) ? d2[v] : d1[v];
            upv[c] = w + max(upv[v], other);
        }
        onDiam.assign(N, 0);
        for (int v = 1; v <= n; v++) {
            ll a = upv[v], b = 0;                        // top two arms
            for (auto [c, w] : g[v]) if (c != parent[v]) {
                ll arm = d1[c] + w;
                if (arm > a) { b = a; a = arm; } else if (arm > b) b = arm;
            }
            onDiam[v] = (a + b == D);
        }

        // ---------- centre + branch labels (unit weights) ----------
        cdep.assign(N, -1); branch.assign(N, -1);
        if (!unit) return;
        R = D / 2;
        int x = B; for (ll k = 0; k < R; k++) x = parA[x];
        c1 = x; c2 = (D % 2 == 1) ? parA[x] : -1;
        queue<int> q; cdep[c1] = 0; q.push(c1);
        if (c2 >= 0) { cdep[c2] = 0; branch[c1] = 0; branch[c2] = 1; q.push(c2); }
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto [v, w] : g[u]) if (cdep[v] < 0) {
                cdep[v] = cdep[u] + 1; branch[v] = (c2 < 0 && u == c1) ? v : branch[u]; q.push(v);
            }
        }
    }

    bool isAnc(int u, int v) const { return tin[u] <= tin[v] && tout[v] <= tout[u]; }
    int lca(int u, int v) const {
        if (isAnc(u, v)) return u;
        if (isAnc(v, u)) return v;
        for (int k = LOG - 1; k >= 0; k--) if (!isAnc(up[k][u], v)) u = up[k][u];
        return up[0][u];
    }
    ll dist(int u, int v) const { return droot[u] + droot[v] - 2 * droot[lca(u, v)]; }
    int hops(int u, int v) const { return dep[u] + dep[v] - 2 * dep[lca(u, v)]; }
    int kthAnc(int v, int k) const {
        if (k > dep[v]) return -1;
        for (int b = 0; b < LOG; b++) if (k >> b & 1) v = up[b][v];
        return v;
    }
    int kthOnPath(int u, int v, int k) const {         // k = 0 -> u, k = hops -> v
        int w = lca(u, v), du = dep[u] - dep[w], dv = dep[v] - dep[w];
        if (k < 0 || k > du + dv) return -1;
        return k <= du ? kthAnc(u, k) : kthAnc(v, du + dv - k);
    }
    vector<int> centroids() const {
        vector<int> res;
        for (int v = 1; v <= n; v++) {
            int mx = n - sz[v];
            for (auto [c, w] : g[v]) if (c != parent[v]) mx = max(mx, sz[c]);
            if (2 * mx <= n) res.push_back(v);
        }
        return res;
    }
    // unordered pairs at distance exactly D (unit weights). Swap the counter
    // for your own property: e.g. map<int, map<char,ll>> keyed by branch.
    ll countDiameterPairs() const {
        if (n == 1 || !unit) return 0;
        unordered_map<int, ll> cnt;
        for (int v = 1; v <= n; v++) if (cdep[v] == R) cnt[branch[v]]++;
        ll total = 0, ans = 0;
        for (auto& [b, c] : cnt) { ans += c * total; total += c; }
        return ans;
    }
};

void dfs(ll u, ll parent, Tree & t, vl & change){

    for(auto & [child, weight] : t.g[u]){
        if(child == parent) continue;
        change[child] += change[u];
        dfs(child, u, t, change);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    Tree t(n);
    vpll events; events.push_back({0,0});
    for(int i = 0; i < n - 1; i++){
        ll u, v; cin >> u >> v;
        events.push_back({u,v});
        t.add(u,v);
    }
    t.build();
    ll q; cin >> q;
    vl ch(n + 1);
    for(int i = 0; i < q; i++){
        ll type, position, val; cin >> type >> position >> val;
        ll a = events[position].f;
        ll b = events[position].s;
        if(type == 1){
            if(t.dep[a] < t.dep[b]){
                ch[1] += val;
                ch[b] -= val;
            }
            else{
                ch[a] += val;
            }

        }
        else{
            if(t.dep[a] < t.dep[b]){
                ch[b] += val;
            }
            else{
                ch[1]+= val;
                ch[a]-= val;
            }
        }

    }
    dfs(1, 0, t, ch);
    for(int i = 1; i <= n; i++){
        cout << ch[i] << "\n";
    }
}
