// Throwing the Die
// https://atcoder.jp/contests/abc266/tasks/abc266_e
#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<double> dp(n + 1);
    dp[1] = 3.5;
    for(int i = 2; i <= n; i++){
        double prev_ev = dp[i-1];
        double numbers_less_than = 0;
        for(int i = 1; i < prev_ev; i++){
            numbers_less_than += 1;
        }
        double numbers_greater_than = 6.0 - numbers_less_than;
        double greater_total = 0;
        double greater_count = 0;
        for(int i = 1; i <= 6; i++){
            if(i >= prev_ev){
                double num = i;
                greater_total += num;
                greater_count += 1;
            }
        }
        greater_total = greater_total/greater_count;

        double ans = (((numbers_less_than)/6.0)*(prev_ev)) + (((numbers_greater_than)/6.0)*(greater_total));
        dp[i] = ans;
    }
    cout << fixed << setprecision(12);
    cout << dp[n] << "\n";
}
