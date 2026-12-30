// Digit Sum
// https://atcoder.jp/contests/dp/tasks/dp_s

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vll vector<vl>

const ll MOD = 1e9 + 7;

ll go(int pos, int modulo, int tight, string & n, vector<vll> & memo, int div){
    if(pos == n.size()){
       if(modulo == 0) return 1;
       else return 0;
    }
    if(memo[pos][modulo][tight] != -1) return memo[pos][modulo][tight];

    ll limit = 9;
    if(tight) limit = n[pos] -'0';
    ll ans = 0;
    for(int d = 0; d <= limit; d++){
        int newTight = tight && (d==limit);
        int newModulo = (modulo%div + d%div)%div;
        ans += go(pos + 1, newModulo, newTight, n, memo, div)%MOD;
        ans = ans%MOD;
    }
    memo[pos][modulo][tight] = ans%MOD;
    return ans%MOD;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string n; int div; cin >> n >> div;
    ll L = n.size();
    vector<vll> memo(L, vll(div, vl(2, -1)));
    go(0,0,1, n, memo, div);
    cout << (memo[0][0][1] - 1 + MOD)%MOD << "\n";
}
