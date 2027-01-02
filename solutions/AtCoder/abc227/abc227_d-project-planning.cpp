// Project Planning
// https://atcoder.jp/contests/abc227/tasks/abc227_d
// AI-assisted debugging of the binary search upper bound.
#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

bool check(ll mid, vl & a, ll k){
    ll total = 0;
    for(ll element : a){
        ll add = min(mid, element);
        total += add;
    }
    if(total < mid * k){
        return false;
    }
    else{
        return true;
    }

}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vl a(n); for(ll & y: a) cin >> y;

    ll mid;
    ll ans = -1e18;
    ll total = 0;
    for(ll element : a) total += element;
    ll left = 0;
    ll right = total / k;
    //Looking for maximum amount of projects P to be made.
    //So binary search is T T T T F F F F F F F.......
    while(left <= right){
        mid = left + (right - left)/2;
        if(check(mid, a, k)){
            ans = max(mid, ans);
            left = mid + 1;
        }
        else{
            right = mid - 1;
        }
    }
    cout << ans << "\n";

}
