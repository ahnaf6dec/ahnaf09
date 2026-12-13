#include <bits/stdc++.h>
#define endl '\n'
using namespace std;
using ll = long long;

const int MOD = 1e9 + 7;

// 1. General Recursion: Time O(N), Space O(N)
ll power_rec(ll x, ll n) {
  if (n == 0) return 1;
  return (x % MOD * power_rec(x, n - 1)) % MOD;
}

// 2. Top-Down (Binary Exponentiation): Time O(log N), Space O(log N)
ll power_top_down(ll x, ll n) {
  if (n == 0) return 1;
  ll half = power_top_down(x, n / 2);
  ll res = (half * half) % MOD;
  if (n % 2 == 1) {
    res = (res * (x % MOD)) % MOD;
  }
  return res;
}

// 3. Iterative (Binary Exponentiation): Time O(log N), Space O(1) -> Best for
// CP
ll power_iter(ll x, ll n) {
  ll res = 1;
  x %= MOD;
  while (n > 0) {
    if (n & 1) res = (res * x) % MOD;  // If n is odd
    x = (x * x) % MOD;
    n >>= 1;  // Divide n by 2
  }
  return res;
}

void solve() {
  ll x, n;
  if (!(cin >> x >> n)) return;

  // cout << power_rec(x, n) << endl;
  // cout << power_top_down(x, n) << endl;
  cout << power_iter(x, n) << endl;
}

int main() {
  cin.tie(0)->sync_with_stdio(0);

  int t = 1;
  // cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
