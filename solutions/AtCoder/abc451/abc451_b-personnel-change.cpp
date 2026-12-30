// Personnel Change
// https://atcoder.jp/contests/abc451/tasks/abc451_b

#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define vl vector<ll>

const ll N = 2e5 + 5;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll N, M; cin >> N >> M;
    vl A(M+1); vl B(M+1);
    for(int i = 1; i <= N; i++){
        ll a, b; cin >> a >> b;
        A[a]+=1;
        B[b] += 1;
    }
    for(int dep = 1; dep <= M; dep++){
        cout << B[dep] - A[dep] << "\n";
    }
}
