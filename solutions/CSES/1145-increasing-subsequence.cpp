// Increasing Subsequence
// https://cses.fi/problemset/task/1145

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a(n); for(ll & y: a) cin >> y;
    vl tails; //tails[k] is the smallest element at end of chain length k+1;
    for(ll element : a){
            ll idx = lower_bound(all(tails), element) - tails.begin();
            if(idx == tails.size()){
                tails.push_back(element);
                continue;
            }
            tails[idx] = element;

    }
    cout << tails.size() << "\n";
}
