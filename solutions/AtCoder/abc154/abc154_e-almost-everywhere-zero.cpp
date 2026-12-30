// Almost Everywhere Zero
// https://atcoder.jp/contests/abc154/tasks/abc154_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vll vector<vl>

const ll N = 2e5 + 5;

ll go(ll pos, ll count, ll tight, string & N, ll k, vector<vll> & memo){
    if(pos == N.size()){
        if(count == k) return 1;
        else return 0;
    }
    if(memo[pos][count][tight]!= 0) return memo[pos][count][tight];
    int limit = 9;
    if(tight) limit = N[pos] - '0';
    ll ans = 0;
    for(int d = 0; d <= limit; d++){
        int newTight = tight && (d == limit);
        int cur_count = count;
        if(d != 0) cur_count += 1;
        if(cur_count > k) break;
        ans += go(pos + 1, cur_count, newTight, N, k, memo);
    }
    memo[pos][count][tight] = ans;
    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string N; cin >> N;
    ll k; cin >> k;
    vector<vll> memo(101, vll(110, vl(2, 0)));
    ll ansa = go(0,0,1,N,k,memo);
    cout << memo[0][0][1] << "\n";
}
