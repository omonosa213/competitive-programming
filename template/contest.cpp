#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>   // ADD
#include <ext/pb_ds/tree_policy.hpp>       // ADD
using namespace std;
using namespace __gnu_pbds;
#if __has_include(<atcoder/all>)
#include <atcoder/all>
using namespace atcoder;
using mint = modint998244353;
#endif
#define ll long long
#define vl vector<ll>
#define vll vector<vl>
#define vb vector<bool>
#define f first
#define s second
#define pll pair<ll, ll>
#define vpll vector<pll>
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
const ll MOD = 1e9 + 7;
const ll N = 2e5 + 5;
vector<vector<pll>> adj(N);

typedef tree<ll, null_type, less<ll>, rb_tree_tag,
             tree_order_statistics_node_update> ordered_set;

using S = ll;
using F = ll;
S op(S a, S b) { return min(a, b); }
S e() { return LLONG_MAX; }
S mapping(F f, S x) { return x + f; }
F composition(F f, F g) { return f + g; }
F id() { return 0; }

// =====================================================================
//  TREE TEMPLATE  (all iterative, no recursion; 1-INDEXED vertices 1..n)
// ---------------------------------------------------------------------
//  Tree t(n);  t.add(u, v)  or  t.add(u, v, w);  t.build();
//  "none" is always -1. Index 0 is an unused dummy.
//
//  ROOTED AT 1 (after build)
//    parent[v] (-1 for root), dep[v] (edges from root), droot[v] (weighted)
//    sz[v] subtree size, tin/tout (Euler times), order (BFS order)
//    isAnc(u,v)       u is an ancestor of v (or u == v)
//    lca(u,v)         lowest common ancestor             O(log n)
//    dist(u,v)        weighted distance                  O(log n)
//    hops(u,v)        number of edges on the path        O(log n)
//    kthAnc(v,k)      k-th ancestor (-1 if none)         O(log n)
//    kthOnPath(u,v,k) k-th vertex on path u->v (k=0 is u)O(log n)
//    centroids()      1 or 2 centroids
//
//  DIAMETER (works with weights)
//    D, A, B          diameter length and one pair of ends
//    dA[v], dB[v]     distance from A / from B
//    ecc[v]           farthest distance from v (= max(dA,dB))
//    isEnd[v]         v ends SOME diameter
//    onDiam[v]        v lies on SOME diameter  (rerooting)
//
//  CENTRE + BRANCH LABELS (unit weights only: unit == true)
//    R = D/2, c1 (and c2 if D odd, centre edge c1-c2)
//    cdep[v]          edges from the centre (own side's centre if D odd)
//    branch[v]        even D: child of centre v hangs under (-1 = centre)
//                     odd  D: 0 = c1 side, 1 = c2 side
//    RULE: diameter endpoints = cdep == R, from DIFFERENT branches
//    countDiameterPairs()   example of the running-total pattern
// =====================================================================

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

struct Fenwick {
    int n;
    vl bit;

    void init(int size) {
        n = size;
        bit.assign(n + 1, 0);
    }

    void add(int i, ll v) {
        while (i <= n) {
            bit[i] = bit[i]%MOD + v%MOD;
            bit[i] = bit[i]%MOD;
            i += i & -i;
        }
    }

    ll sum(int i) {
        ll s = 0;
        while (i > 0) {
            s = s%MOD + bit[i]%MOD;
            s = s%MOD;
            i -= i & -i;
        }
        return s%MOD;
    }

    ll rangeSum(int l, int r) {
        if (l > r) return 0;
        return (sum(r)%MOD - sum(l - 1)%MOD + MOD)%MOD;
    }
};


struct DoubleHash {
    static const long long MOD1 = 1000000007;
    static const long long MOD2 = 1000000009;
    static const long long BASE1 = 313;
    static const long long BASE2 = 317;
    vector<long long> h1, p1, h2, p2;
    string s;

    DoubleHash(const string& str) : s(str) {
        int n = s.size();
        h1.assign(n + 1, 0);
        p1.assign(n + 1, 1);
        h2.assign(n + 1, 0);
        p2.assign(n + 1, 1);
        for (int i = 0; i < n; i++) {
            p1[i + 1] = (p1[i] * BASE1) % MOD1;
            h1[i + 1] = (h1[i] * BASE1 + s[i]) % MOD1;
            p2[i + 1] = (p2[i] * BASE2) % MOD2;
            h2[i + 1] = (h2[i] * BASE2 + s[i]) % MOD2;
        }
    }

    pair<long long, long long> get(int l, int r) {
        long long res1 = (h1[r + 1] - h1[l] * p1[r - l + 1]) % MOD1;
        if (res1 < 0) res1 += MOD1;
        long long res2 = (h2[r + 1] - h2[l] * p2[r - l + 1]) % MOD2;
        if (res2 < 0) res2 += MOD2;
        return {res1, res2};
    }

    int lcp(int l1, int r1, DoubleHash& other, int l2, int r2) {
        int low = 0, high = min(r1 - l1 + 1, r2 - l2 + 1), ans = 0;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (mid == 0 || get(l1, l1 + mid - 1) == other.get(l2, l2 + mid - 1)) {
                ans = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return ans;
    }

    bool less_than(int l1, int r1, DoubleHash& other, int l2, int r2) {
        int len1 = r1 - l1 + 1;
        int len2 = r2 - l2 + 1;
        int k = lcp(l1, r1, other, l2, r2);
        if (k == min(len1, len2)) return len1 < len2;
        return s[l1 + k] < other.s[l2 + k];
    }

    int lcp(int l1, int r1, int l2, int r2) {
        return lcp(l1, r1, *this, l2, r2);
    }

    bool less_than(int l1, int r1, int l2, int r2) {
        return less_than(l1, r1, *this, l2, r2);
    }
};

vl sieve(ll no) {
    vb isPrime(no + 1, true);
    isPrime[0] = false;
    isPrime[1] = false;
    vl primes;
    for (ll i = 2; i * i <= no; i++) {
        if (isPrime[i]) {
            for (ll j = i * i; j <= no; j += i) isPrime[j] = false;
        }
    }
    for (ll i = 2; i <= no; i++) {
        if (isPrime[i]) primes.push_back(i);
    }
    return primes;
}

vl multiples(ll n) {
    vl mult;
    for (ll i = n; i <= 200000; i += n) mult.push_back(i);
    return mult;
}

ll powerMod(ll a, ll b, ll m) {
    ll res = 1;
    a %= m;
    while (b > 0) {
        if (b & 1) res = res * a % m;
        a = a * a % m;
        b >>= 1;
    }
    return res;
}

ll C(ll n, ll r) {
    static vector<ll> f, g;
    if (f.empty()) {
        ll M = 4e5 + 5;
        f.resize(M); g.resize(M); f[0] = 1;
        for (ll i = 1; i < M; i++) f[i] = f[i - 1] * i % MOD;
        ll e = MOD - 2, b = f[M - 1]; g[M - 1] = 1;
        while (e) { if (e & 1) g[M - 1] = g[M - 1] * b % MOD; b = b * b % MOD; e >>= 1; }
        for (ll i = M - 1; i > 0; i--) g[i - 1] = g[i] * i % MOD;
    }
    if (r < 0 || n < 0 || r > n) return 0;
    return f[n] * g[r] % MOD * g[n - r] % MOD;
}

// Dijkstra's algorithm using the global constant N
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

vl compress(vl &a) {
    vl v = a;
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    for (int i = 0; i < (int)a.size(); i++) {
        a[i] = lower_bound(v.begin(), v.end(), a[i]) - v.begin() + 1;
    }
    return v;
}

const int MAXN = 1000005;
int spf[MAXN];

void smallest_sieve() {
    for (int i = 1; i < MAXN; i++) {
        spf[i] = i;
    }
    for (int i = 2; i * i < MAXN; i++) {
        if (spf[i] == i) {
            for (int j = i * i; j < MAXN; j += i) {
                if (spf[j] == j) {
                    spf[j] = i;
                }
            }
        }
    }
}

vector<int> get_factors(int x) {
    vector<int> factors;
    while (x != 1) {
        factors.push_back(spf[x]);
        x /= spf[x];
    }
    return factors;
}


ll floorDiv(ll p, ll q){
    ll r = p / q;
    if(p % q != 0 && p < 0) r--;
    return r;
}
ll ceilDiv(ll p, ll q){
    ll r = p / q;
    if(p % q != 0 && p > 0) r++;
    return r;
}

long long isqrt(long long n) {
    long long s = (long long)sqrtl((long double)n);
    while (s > 0 && s*s > n) s--;
    while ((s+1)*(s+1) <= n) s++;
    return s;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

}
