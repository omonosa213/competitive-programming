// Changing Jewels
// https://atcoder.jp/contests/abc260/tasks/abc260_c

#include <bits/stdc++.h>
using namespace std;
#define ll long long

ll red_count(ll level, ll x){
    ll ans = 0;
    if(level == 1){
        return 0;
    }
    ans += x + red_count(level - 1, 0);
    return ans;
}

ll blue_count(ll level, ll y, ll x){
    ll ans = 0;
    ll additional_blue_count = red_count(level, x);
    if(level == 1){
        ans += 1;
        return ans;
    }
    ans += (additional_blue_count + y)*blue_count(level - 1, y, x);
    return ans;
}

int main(){
    long long n, x, y;
    cin >> n >> x >> y;

    vector<long long> R(n+1), B(n+1);
    R[1] = 0;
    B[1] = 1;

    for(int i = 2; i <= n; i++){
        B[i] = R[i-1] + y * B[i-1];
        R[i] = R[i-1] + x * B[i];
    }

    cout << R[n] << endl;
}
