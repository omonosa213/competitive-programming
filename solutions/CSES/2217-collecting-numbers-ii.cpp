// Collecting Numbers II
// https://cses.fi/problemset/task/2217

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>
#define vb vector<bool>

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q; cin >> n >> q;
    vl a(n); for(ll & y: a) cin >> y;
    vl pos(n+1); for(int i = 1; i <=n; i++) pos[a[i-1]] = i;
    vb bad_pairs(n+1);
    ll cnt = 1;
    for(int i = 1; i < n; i++){
        if(pos[i] > pos[i + 1]) {cnt += 1; bad_pairs[i] = true;}
    }

    for(int i = 1; i <= q; i++){
        set<ll> st;
        ll c; ll d; cin >> c >> d;
        ll c_val = a[c-1];
        ll d_val = a[d-1];

        st.insert(c_val -1); st.insert(c_val);
        st.insert(d_val-1); st.insert(d_val);

        for(ll element :st){
            if(element >= 1 && element < n) cnt -= bad_pairs[element];
        }

        ll pos_c = pos[c_val]; ll pos_d = pos[d_val];
        a[c-1] = d_val; a[d-1] = c_val;
        pos[c_val] = pos_d; pos[d_val] = pos_c;

        for(ll element : st){
            if(element >= 1 && element < n){
                bad_pairs[element] = pos[element] > (pos[element+1]);
                cnt += bad_pairs[element];
            }
        }

        cout << cnt << "\n";

    }
}
