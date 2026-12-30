// Increment All Divisors
// https://atcoder.jp/contests/abc474/tasks/abc474_f

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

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

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl A(n); for(ll & y : A) cin >> y;
    vl a(n+1);
    vl b(n + 1);

    for(int i = n; i >= 1; i--){
        a[i] = 1;
        b[i] = -A[i-1];
        for(int j = 2*i; j <= n; j = j + i){
            a[i] -= a[j];
            b[i] -= b[j];
        }
    }

    bool bad = false;
    ll lo = LLONG_MIN;
    ll hi = LLONG_MAX;
    for(int i = 1; i <= n; i++){
        if(a[i] > 0){
            lo = max(lo, ceilDiv(-b[i], a[i]));
        }
        else if(a[i]<0){
            hi = min(hi, floorDiv(b[i], -a[i]));
        }
        else if(b[i] < 0){
            bad = true;
        }
    }

    if(bad || (lo > hi)){
        cout << -1 << "\n";
    }
    else{
        cout << lo - A[0] << "\n";
    }
}
