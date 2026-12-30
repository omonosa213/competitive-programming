// Rectangle Cutting
// https://cses.fi/problemset/task/1744

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vll vector<vl>
#define s second

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll H, W; cin >> H >> W;
    vll dp(500+1, vl(500+1, 9e18));
    ll s = min(H,W);
    for(int i = 1; i <= s; i++){
        dp[i][i] = 0;
    }
    for(int i = 1; i <= H; i++){
        for(int j = 1; j <= W; j++){
            for(int hc = 1; hc < i; hc++){
                dp[i][j] = min(dp[i][j], 1 + dp[hc][j] + dp[i-hc][j]);
            }
            for(int vc = 1; vc < j; vc ++){
                dp[i][j] = min(dp[i][j], 1 + dp[i][vc] + dp[i][j-vc]);
            }
        }
    }
    cout << dp[H][W] << "\n";
}
