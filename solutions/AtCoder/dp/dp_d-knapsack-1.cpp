// Knapsack 1
// https://atcoder.jp/contests/dp/tasks/dp_d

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
    vl dp(w + 1, 0);
    for(auto & [we, v]: a){
        for(int i = w; i - we >= 0; i--){
            dp[i] = max(dp[i], dp[i-we] + v);
        }
    }
    cout << dp[w] << "\n";
}
