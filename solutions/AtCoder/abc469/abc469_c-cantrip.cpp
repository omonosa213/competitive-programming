// Cantrip
// https://atcoder.jp/contests/abc469/tasks/abc469_c

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define s second
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    string s; cin >> s;
    vl count(n+1);
    vl xes;
    for(int i = 1; i <= n; i++){
        count[i] = count[i-1] + (s[i-1] == 'o');
        if(s[i-1] == 'x'){
            xes.push_back(i);
        }
    }
    ll bags;
    for(int i = 1; i <= n; i++){
        bags = count[i];
        ll idx = upper_bound(all(xes), i) - xes.begin();
        ll nidx = idx + count[i] - 1;
        if(nidx < xes.size()){
            cout << xes[nidx] << "\n";
        }
        else{
            cout << n << "\n";
        }

    }
}
