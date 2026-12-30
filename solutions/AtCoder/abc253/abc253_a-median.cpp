// Median?
// https://atcoder.jp/contests/abc253/tasks/abc253_a

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vl a(3); for(ll & y: a) cin >> y;
    vl b = a;
    sort(all(b));
    if(b[1] == a[1]){
        cout << "Yes" << "\n";
    }
    else{
        cout << "No" << "\n";
    }
}
