// Counting Numbers
// https://cses.fi/problemset/task/2220

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vll vector<vl>
#define f first
#define s second

const ll N = 2e5 + 5;

ll go(int pos, int last, int tight, string& N, vector<vll>& memo){
    if(pos == N.size()){
        return 1;
    }
    if(memo[pos][last][tight] != -1) return memo[pos][last][tight];
    int limit = 9;
    if(tight) limit = N[pos] - '0';
    ll ans = 0;

    for(int d = 0; d <= limit; d++){
        int newTight = ((tight) && (d == limit)) ? 1 : 0;
        if(last == 10 && d == 0){
           ans += go(pos + 1, 10, newTight, N, memo);
        }
        else if(d != last){
            ans += go(pos + 1, d, newTight, N, memo);
        }
    }
    memo[pos][last][tight] = ans;
    return ans;
}

ll f(ll X){
    if(X < 0) return 0;
    string s = to_string(X);
    vector<vll> memo(20, vll(11, vl(2,-1)));
    return go(0, 10, 1, s, memo);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll a, b; cin >> a >> b;
    ll ansa = f(b);
    ll ansb= f(a-1);
    cout << ansa - ansb << "\n";
}
