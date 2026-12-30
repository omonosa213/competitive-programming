// Max,Min Query
// https://atcoder.jp/contests/abc253/tasks/abc253_c

#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    set<ll> st;
    map<ll,ll> mp;
    for(int i = 0; i < n; i++){
        ll type; cin >> type;
        if(type == 1){
            ll no; cin >> no;
            st.insert(no);
            mp[no] += 1;
        }
        else if(type == 2){
            ll no; ll c; cin >> no >> c;
            mp[no] = max(0LL, mp[no] - c);
            if(mp[no] == 0){
                st.erase(no);
            }
        }
        else{
            ll max_element = *st.rbegin();
            ll min_element = *st.begin();
            ll result = max_element - min_element;
            cout << result << "\n";
        }
    }
}
