// Alternating Costs
// https://atcoder.jp/contests/abc462/tasks/abc462_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long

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
    for(int i = 0; i < n; i++){
        ll A, B, X, Y; cin >> A >> B >> X >> Y;
        ll x = abs(X);
        ll y = abs(Y);
        ll m = min(x, y);
        ll balanced_cost = 2*m * min(A, B);
        ll rem_cost = 0;
        if(x >= y){
            ll d = x - y;
            ll big  = max(A,B);
            ll small = min(A,B);
            big = min(big, 3*small);
            if(small == A){
                ll small_cost = ceilDiv(d,2)*small;
                ll big_cost = floorDiv(d,2)*big;
                rem_cost = small_cost + big_cost;
            }
            else{
                ll small_cost = floorDiv(d,2)*small;
                ll big_cost = ceilDiv(d,2)*big;
                rem_cost = small_cost + big_cost;
            }
        }
        else{
            ll d = y - x;
            ll big  = max(A,B);
            ll small = min(A,B);
            big = min(big, 3*small);
            if(small == B){
                ll small_cost = ceilDiv(d,2)*small;
                ll big_cost = floorDiv(d,2)*big;
                rem_cost = small_cost + big_cost;
            }
            else{
                ll small_cost = floorDiv(d,2)*small;
                ll big_cost = ceilDiv(d,2)*big;
                rem_cost = small_cost + big_cost;
            }

        }
        ll total = balanced_cost + rem_cost;
        cout << total << "\n";
    }
}
