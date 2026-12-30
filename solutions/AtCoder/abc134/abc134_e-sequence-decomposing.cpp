// Sequence Decomposing
// https://atcoder.jp/contests/abc134/tasks/abc134_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a; vl ra;
    for(int i = 0; i < n; i++){
        ll c; cin >> c;
        a.push_back(c);
    }
    for(int i = n - 1; i>= 0; i--){
        ra.push_back(a[i]);
    }
    vl tails; //where tails[idx] is the minimum element that ends length sequence idx + 1;
    for(ll element : ra){
        ll idx = upper_bound(all(tails), element) - tails.begin();
        if(idx == tails.size()){
            tails.push_back(element);
        }
        else{
            tails[idx] = element;
        }
    }

    cout << tails.size() << "\n";
}
