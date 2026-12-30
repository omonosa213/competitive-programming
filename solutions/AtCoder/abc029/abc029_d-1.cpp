// 1
// https://atcoder.jp/contests/abc029/tasks/abc029_d

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vll vector<vl>

const ll N = 2e5 + 5;

ll go(ll pos, ll count, ll tight, string & N, vector<vll> & memo){
    if(pos == N.size()){
        return count;
    }
    if(memo[pos][count][tight]!= 0) return memo[pos][count][tight];

    ll limit = 9;
    if(tight) limit = N[pos] - '0';
    ll ans = 0;

    for(ll d = 0; d <= limit; d++){
        ll newTight = tight && (d==limit);
        ll newcount = count;
        if(d == 1) newcount += 1;
        ans += go(pos + 1, newcount, newTight, N, memo);
    }
    return memo[pos][count][tight] = ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string n; cin >> n;
    vector<vll> memo(11, vll(11, vl(2, 0)));
    go(0, 0, 1, n, memo);
    cout << memo[0][0][1] << "\n";
}
