// K Factors（★5）
// https://atcoder.jp/contests/typical90/tasks/typical90_ad

#include <bits/stdc++.h>
using namespace std;
#define ll long long

const ll N = 1e7 + 5;

vector<int> siev(N + 1);

void smallest_sieve(ll n){
    for(int i = 2; i * i <= n; i++){
        if(siev[i] != 0) continue;
        siev[i] = i;
        for(int j = i*i; j <= n; j = j + i){
            if(siev[j]!= 0) continue;
            siev[j] = i;
        }
    }
    for(int i = 2; i <=n; i++){
        if(siev[i] == 0) siev[i] = i;
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; ll k; cin >> n >> k;
    smallest_sieve(n);
    ll count = 0;

    for(int i = 2; i <= n; i++){
        ll cur_pfactor = -1;
        ll cnt = 0;
        ll cand = i;
        while(cand > 1){
            int p = siev[cand];
            if(p != cur_pfactor) cnt+=1;
            cur_pfactor = p;
            cand = cand/p;
        }
        if(cnt >= k) count += 1;
    }

    cout << count << "\n";
}
