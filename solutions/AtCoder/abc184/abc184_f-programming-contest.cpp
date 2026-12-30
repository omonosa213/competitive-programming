// Programming Contest
// https://atcoder.jp/contests/abc184/tasks/abc184_f

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, T; cin >> n >> T;
    vl a(n); for(ll & y : a) cin >> y;
    vl sf; vl tf; sf.push_back(0);
    tf.push_back(0);
    ll hf = n / 2;
    ll S = 1;
    for(int i = 0; i < hf; i++){
        for(int j = 0; j < S; j++){
            ll cand = sf[j] + a[i];
            sf.push_back(cand);
        }
        S*=2;
    }
    ll t = 1;
    for(int i = hf; i < n; i++){
        for(int j = 0; j < t; j++){
            ll cand = tf[j] + a[i];
            tf.push_back(cand);
        }
        t*=2;
    }
    sort(all(sf)); sort(all(tf));
    ll ans = 0;
    for(ll element : sf){
        if(element > T) continue;
        ll remainder = T - element;
        ll p = upper_bound(all(tf), remainder) - tf.begin();
        p -= 1;
        ll su = element + tf[p];
        ans = max(ans, su);
    }
    cout << ans << "\n";
}
