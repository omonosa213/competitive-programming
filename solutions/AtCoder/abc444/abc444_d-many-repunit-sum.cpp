// Many Repunit Sum
// https://atcoder.jp/contests/abc444/tasks/abc444_d

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define s second
#define all(x) x.begin(), x.end()

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    deque<ll> a;
    for(int i = 0; i < n; i++){
        ll an; cin >> an;
        a.push_front(an);
    }
    sort(all(a));
    ll max_element = a[n-1];
    ll carry = 0;
    string s = "";
    for(int i = 1; i <= max_element; i++){
        ll ans = a.size() + carry;
        if(i == max_element){
            string ac = to_string(ans);
            reverse(all(ac));
            s += ac;
            continue;
        }
        carry = ans / 10;
        ll put_back = (ans % 10);
        string add = to_string(put_back);
        s += add;
        ll no = a.size();
        while(!a.empty() && a[0] == i){
            a.pop_front();
            no = a.size();
        }
    }
    reverse(all(s));
    cout << s << "\n";
}
