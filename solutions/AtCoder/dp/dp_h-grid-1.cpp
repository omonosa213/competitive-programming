// Grid 1
// https://atcoder.jp/contests/dp/tasks/dp_h

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vll vector<vl>
#define s second

const ll MOD = 1e9 + 7;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll H, W; cin >> H >> W;
    vector<string> grid;
    for(int i = 0; i < H; i++){
        string s; cin >> s;
        grid.push_back(s);
    }
    vll dp(H + 1, vl(W + 1));
    dp[1][1] = 1;
    for(int i = 2; i <= H; i++){
        if(grid[i-1][0] == '#') continue;
        dp[i][1] = dp[i-1][1];
    }
    for(int i = 2; i <= W; i++){
        if(grid[0][i-1] == '#') continue;
        dp[1][i] = dp[1][i-1];
    }
    for(int i = 2; i <=  H; i++){
        for(int j = 2; j <= W; j++){
            if(grid[i-1][j-1] == '#'){
                continue;
            }
            ll cnt = (dp[i-1][j]%MOD + dp[i][j-1]%MOD)%MOD;
            dp[i][j] = cnt;
        }
    }

    cout << dp[H][W] << "\n";
}
