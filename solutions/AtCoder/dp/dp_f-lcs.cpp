// LCS
// https://atcoder.jp/contests/dp/tasks/dp_f

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vll vector<vl>
#define s second
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s, t; cin >> s >> t;
    vll dp(s.size() + 1, vl(t.size() + 1));
    if(s[0]==t[0]) dp[1][1] = 1;
    for(int j = 2; j <= t.size(); j++){
        if(s[0]==t[j-1]){
            dp[1][j] = 1;
        }
        else{
            dp[1][j] = dp[1][j-1];
        }
    }
    for(int i = 2; i <= s.size(); i++){
        if(t[0]==s[i-1]){
            dp[i][1] = 1;
        }
        else{
            dp[i][1] = dp[i-1][1];
        }
    }

    for(int i = 2; i <= s.size(); i++){
        for(int j = 2; j <= t.size(); j++){
            if(s[i-1]==t[j-1]){
                dp[i][j] = dp[i-1][j-1] + 1;
            }
            else{
                dp[i][j] = max(dp[i][j-1], dp[i-1][j]);
            }
        }
    }
    string ans = "";
    ll i = s.size(); ll j = t.size();
    while(i > 0 && j > 0){
        if(s[i-1] == t[j-1]){
            ans += s[i-1];
            i -= 1;
            j -= 1;
        }
        else{
            if(dp[i][j-1] > dp[i-1][j]){
                j-=1;
            }
            else{
                i-=1;
            }
        }
    }
    reverse(all(ans));
    cout << ans;
}
