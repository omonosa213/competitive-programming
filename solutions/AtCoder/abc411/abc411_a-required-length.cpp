// Required Length
// https://atcoder.jp/contests/abc411/tasks/abc411_a

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define s second

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s; cin >> s;
    ll n; cin >> n;
    if(s.size() < n){
        cout << "No" << "\n";
    }
    else{
        cout << "Yes" << "\n";
    }
}
