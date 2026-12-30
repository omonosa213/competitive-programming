// GCD of Subset
// https://atcoder.jp/contests/abc393/tasks/abc393_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

const ll MAXN = 1000005;
ll spf[MAXN];

void smallest_sieve() {
    for (ll i = 1; i < MAXN; i++) {
        spf[i] = i;
    }
    for (ll i = 2; i * i < MAXN; i++) {
        if (spf[i] == i) {
            for (ll j = i * i; j < MAXN; j += i) {
                if (spf[j] == j) {
                    spf[j] = i;
                }
            }
        }
    }
}

vl precomputeMultiples(const vl& arr, ll max_val) {
    vl freq(max_val + 1, 0);
    for (ll x : arr) {
        if (x <= max_val && x >= 1) {
            freq[x]++;
        }
    }

    vl mult_count(max_val + 1, 0);
    for (ll d = 1; d <= max_val; ++d) {
        for (ll multiple = d; multiple <= max_val; multiple += d) {
            mult_count[d] += freq[multiple];
        }
    }

    return mult_count;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    smallest_sieve();
    ll n, d; cin >> n >> d;
    vl freq(2e6);
    vl a;
    for(int i = 0; i < n; i++){
        ll c; cin >> c;
        a.push_back(c);
        freq[c]+=1;
    }
    vl t(2e6);
    for(ll i = 1; i <= 2e6; i++){
        for(ll j = i; j <= 2e6; j = j + i){
            t[i] += freq[j];
        }
    }
    vl u(2e6);
    for(ll i = 1; i <= 2e6; i++){
        if(t[i] < d) continue;
        for(ll j = i; j <= 2e6; j= j + i){
            u[j] = i;
        }
    }
    for(ll element : a){
        cout << u[element] << "\n";
    }
}
