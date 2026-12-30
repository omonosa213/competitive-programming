// Increasing Subsequence II
// https://cses.fi/problemset/task/1748

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define s second

const ll MOD = 1e9 + 7;

struct Fenwick {
    int n;
    vl bit;

    void init(int size) {
        n = size;
        bit.assign(n + 1, 0);
    }

    void add(int i, ll v) {
        while (i <= n) {
            bit[i] = bit[i]%MOD + v%MOD;
            bit[i] = bit[i]%MOD;
            i += i & -i;
        }
    }

    ll sum(int i) {
        ll s = 0;
        while (i > 0) {
            s = s%MOD + bit[i]%MOD;
            s = s%MOD;
            i -= i & -i;
        }
        return s%MOD;
    }

    ll rangeSum(int l, int r) {
        if (l > r) return 0;
        return (sum(r)%MOD - sum(l - 1)%MOD + MOD)%MOD;
    }
};

vl compress(vl &a) {
    vl v = a;
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    for (int i = 0; i < (int)a.size(); i++) {
        a[i] = lower_bound(v.begin(), v.end(), a[i]) - v.begin() + 1;
    }
    return v;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vl a(n); for(ll & y : a) cin >> y;
    vl v = compress(a);
    Fenwick ft;
    ft.init(n);
    ll cnt = 0;
    for(ll element : a){
        ft.add(element, 1);
        cnt = cnt%MOD + 1;
        cnt = cnt%MOD;
        ll su = ft.rangeSum(1, element -1);
        cnt = cnt%MOD + su%MOD;
        cnt = cnt % MOD;
        ft.add(element, su%MOD);
    }
    cout << cnt%MOD << "\n";
}
