// Yet Another Sigma Problem
// https://atcoder.jp/contests/abc353/tasks/abc353_e

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define s second
#define pll pair<ll, ll>

struct DoubleHash {
    static const long long MOD1 = 1000000007;
    static const long long MOD2 = 1000000009;
    static const long long BASE1 = 313;
    static const long long BASE2 = 317;
    vector<long long> h1, p1, h2, p2;
    string s;

    DoubleHash(const string& str) : s(str) {
        int n = s.size();
        h1.assign(n + 1, 0);
        p1.assign(n + 1, 1);
        h2.assign(n + 1, 0);
        p2.assign(n + 1, 1);
        for (int i = 0; i < n; i++) {
            p1[i + 1] = (p1[i] * BASE1) % MOD1;
            h1[i + 1] = (h1[i] * BASE1 + s[i]) % MOD1;
            p2[i + 1] = (p2[i] * BASE2) % MOD2;
            h2[i + 1] = (h2[i] * BASE2 + s[i]) % MOD2;
        }
    }

    pair<long long, long long> get(int l, int r) {
        long long res1 = (h1[r + 1] - h1[l] * p1[r - l + 1]) % MOD1;
        if (res1 < 0) res1 += MOD1;
        long long res2 = (h2[r + 1] - h2[l] * p2[r - l + 1]) % MOD2;
        if (res2 < 0) res2 += MOD2;
        return {res1, res2};
    }

    int lcp(int l1, int r1, DoubleHash& other, int l2, int r2) {
        int low = 0, high = min(r1 - l1 + 1, r2 - l2 + 1), ans = 0;
        while (low <= high) {
            int mid = low + (high - low) / 2;
            if (mid == 0 || get(l1, l1 + mid - 1) == other.get(l2, l2 + mid - 1)) {
                ans = mid;
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
        return ans;
    }

    bool less_than(int l1, int r1, DoubleHash& other, int l2, int r2) {
        int len1 = r1 - l1 + 1;
        int len2 = r2 - l2 + 1;
        int k = lcp(l1, r1, other, l2, r2);
        if (k == min(len1, len2)) return len1 < len2;
        return s[l1 + k] < other.s[l2 + k];
    }

    int lcp(int l1, int r1, int l2, int r2) {
        return lcp(l1, r1, *this, l2, r2);
    }

    bool less_than(int l1, int r1, int l2, int r2) {
        return less_than(l1, r1, *this, l2, r2);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<string> a(n); for(string & y : a) cin >> y;
    map<pll, ll> mp;
    ll cnt = 0;
    for(string & s : a){
        DoubleHash dh(s);
        for(int k = 0; k < (int)s.size(); k++){
            pll pref = dh.get(0,k);
            cnt += mp[pref];
            mp[pref] += 1;
        }
    }
    cout << cnt << "\n";
}
