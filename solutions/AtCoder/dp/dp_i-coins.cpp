// Coins
// https://atcoder.jp/contests/dp/tasks/dp_i

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<double> prob;
    for(int i = 0; i < n; i++){
        double c; cin >> c;
        prob.push_back(c);
    }
    vector<vector<double>> dp(n+1, vector<double>(n+1));
    dp[0][0] = 1;
    for(int i = 0; i < n; i++){
        for(int w = 0; w <= i; w++){
            dp[i+1][w + 1] += dp[i][w] * (prob[i]);
            dp[i+1][w] += dp[i][w] * (1 - prob[i]);
        }
    }
    double tot = 0;
    for(int w = 0; w <= n; w++){
        if(w > n - w){
            tot += dp[n][w];
        }
    }
    cout << fixed << setprecision(12) << tot << "\n";
}
