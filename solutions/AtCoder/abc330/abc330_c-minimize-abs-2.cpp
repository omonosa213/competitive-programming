// Minimize Abs 2
// https://atcoder.jp/contests/abc330/tasks/abc330_c

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl squares;
    for(ll i = 0; i <= 1e6; i++){
        ll sq = i * i;
        squares.push_back(sq);
    }
    ll me = 9e18;
    for(ll square : squares){
        if(square > n){
            me = min(me, square-n);
            break;
        }
        ll gap = abs(n - square);
        auto fval = upper_bound(all(squares), gap);
        if(fval != squares.end()){
            me = min(me, *fval - gap);
        }
        if(fval != squares.begin()){
            me = min(me, gap - *prev(fval));
        }
    }
    cout << me << "\n";
}
