// Knapsack 2
// https://atcoder.jp/contests/dp/tasks/dp_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define pll pair<ll, ll>
#define vpll vector<pll>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, w; cin >> n >> w;
    vpll a;
    for(int i = 0; i < n; i++){
        ll weight, value; cin >> weight >> value;
        a.push_back({weight, value});
    }
    vl dp(100000 + 1, 9e18); dp[0] = 0;
    for(auto & [we, v]: a){
        for(int i = 100000; i - v >= 0; i--){
            dp[i] = min(dp[i], dp[i-v] + we);
        }
    }
    ll ma = -9e18;
    for(ll i = 0; i <= 100000; i++){
        if(dp[i] <= w){
            ma = max(ma, i);
        }
    }
    cout << ma << "\n";
}
