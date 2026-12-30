// Tasks and Deadlines
// https://cses.fi/problemset/task/1630

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define f first
#define s second
#define pll pair<ll, ll>
#define vpll vector<pll>
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vpll a;
    for(int i = 0; i < n; i++){
        ll c; ll d; cin >> c >> d;
        a.push_back({c,d});
    }
    sort(all(a));
    ll running_sum = 0; ll osum = 0;
    for(int i = 0; i < n; i++){
        pll cand = a[i];
        running_sum += cand.f;
        osum += (cand.s - running_sum);
    }
    cout << osum << "\n";
}
