// Uniqueness
// https://atcoder.jp/contests/abc398/tasks/abc398_c

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a(n); for(ll & y: a) cin >> y;
    map<ll,ll> cnt;
    for(ll element : a){
        cnt[element] += 1;
    }
    ll idx = -1;
    ll me = -9e18;
    for(int i = 1; i<= n; i++){
        if(cnt[a[i-1]] > 1) continue;
        if(me < a[i-1]){
            me = a[i-1];
            idx = i;
        }

    }
    cout << idx << "\n";
}
