// Snuke's Favorite Arrays（★5）
// https://atcoder.jp/contests/typical90/tasks/typical90_ch

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define f first
#define s second

const ll MOD = 1e9 + 7;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q; cin >> n >> q;
    vl f; vl s; vl t; vl w;
    for(int i = 0; i < q; i++){
        ll c, d, e, we; cin >> c >> d >> e >> we;
        f.push_back(c-1); s.push_back(d-1); t.push_back(e-1); w.push_back(we);
    }
    ll total_count = 1;
    for(int column = 0; column < 60; column++){
        ll column_count = 0;
        for(int guess = 0; guess < (1<<n); guess++){
            bool state = true;
            for(int i = 0; i < q; i++){
                ll bitf = (guess >> f[i]) & 1;
                ll bits = (guess >> s[i]) & 1;
                ll bitt = (guess >> t[i]) & 1;
                ll target_or = (w[i] >> column) & 1;
                ll actual_or = bitf | bits | bitt;
                if(actual_or != target_or){state = false; break;}
            }
            if(state){
                column_count += 1;
                column_count = column_count % MOD;
            }

        }
        total_count = (total_count%MOD * column_count%MOD)%MOD;

    }
    cout << total_count << "\n";
}
