// 756
// https://atcoder.jp/contests/abc114/tasks/abc114_d

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define f first
#define rall(x) x.rbegin(), x.rend()
const ll MOD = 1e9 + 7;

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

ll four_four_two(vl & pf_count_vector){
    ll atleast_four = 0;
    ll atleast_two = 0;
    for(ll element : pf_count_vector){
        if(element >= 4) atleast_four += 1;
        else if(element >= 2) atleast_two += 1;
    }
    ll two_fours = C(atleast_four, 2);
    atleast_two = max(0LL, atleast_four - 2 + atleast_two);
    ll one_two = atleast_two;
    ll results = two_fours * one_two;
    return results;
}

ll twenty_four_two(vl & pf_count_vector){
    ll atleast_twenty_four = 0;
    ll atleast_two = 0;
    for(ll element : pf_count_vector){
        if(element >= 24) atleast_twenty_four += 1;
        else if(element >= 2) atleast_two += 1;
    }
    ll second = max(0LL, atleast_twenty_four -1);
    ll result = atleast_twenty_four * (second + atleast_two);
    return result;
}

ll fourteen_two(vl & pf_count_vector){
    ll atleast_fourteen = 0;
    ll atleast_two = 0;
    for(ll element : pf_count_vector){
        if(element >= 14) atleast_fourteen += 1;
        else if(element >= 4) atleast_two += 1;
    }
    ll second = max(0LL, atleast_fourteen - 1);
    ll result = atleast_fourteen * (second + atleast_two);
    return result;
}

ll seventy_four(vl & pf_count_vector){
    ll seventy_four = 0;
    for(ll element : pf_count_vector){
        if(element >= 74) seventy_four += 1;
    }
    ll result = seventy_four;
    return result;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll number; cin >> number;
    smallest_sieve();
    map<ll,ll> pf_count_map;
    for(int value = 2; value <= number; value++){
        int candidate = value;
        while(candidate > 1){
            int smallest_factor = spf[candidate];
            pf_count_map[smallest_factor] += 1;
            candidate = candidate / smallest_factor;
        }
    }
    vl pf_count_vector;
    for(auto & [prime_factor , count] : pf_count_map){
        pf_count_vector.push_back(count);
    }
    sort(rall(pf_count_vector));
    ll fft = four_four_two(pf_count_vector);
    ll tft = twenty_four_two(pf_count_vector);
    ll fot = fourteen_two(pf_count_vector);
    ll svfour = seventy_four(pf_count_vector);
    ll ans = fft + tft + fot + svfour;
    cout << ans << "\n";
}
