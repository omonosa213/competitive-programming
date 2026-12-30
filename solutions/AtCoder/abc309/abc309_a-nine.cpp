// Nine
// https://atcoder.jp/contests/abc309/tasks/abc309_a

#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll ceilDiv(ll p, ll q){
    ll r = p / q;
    if(p % q != 0 && p > 0) r++;
    return r;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m; cin >> n >> m;
    if(ceilDiv(n,3)== ceilDiv(m,3)){
        cout << "Yes" << "\n";
    }
    else{
        cout << "No" << "\n";
    }
}
