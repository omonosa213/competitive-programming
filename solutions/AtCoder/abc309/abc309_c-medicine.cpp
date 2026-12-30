// Medicine
// https://atcoder.jp/contests/abc309/tasks/abc309_c

#include <bits/stdc++.h>
using namespace std;
#define ll long long

const ll N = 2e5 + 5;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll N, K; cin >> N >> K;
    map<ll, ll> mp;
    ll total = 0;
    set<ll> st;
    for(int i = 0; i < N; i++){
        ll time, number; cin >> time >> number;
        st.insert(time);
        mp[time]+= number;
        total += number;
    }

    ll cur_day = 1;
    if(total <= K){
        cout << cur_day << "\n";
        return 0;
    }
    for(auto & [days, value]: mp){
        cur_day += (days - cur_day + 1);
        total -= value;
        if(total <= K){
            cout << cur_day << "\n";
            break;
        }
    }
}
