#include <bits/stdc++.h>
#define endl '\n'
using namespace std;
using ll = long long;

const int MAXN = 1e6 + 5;
const int MOD = 1e9 + 7;

ll dp[MAXN];

// 1. General Recursion: Time O(N), Space O(N)
ll sum_rec(ll n) {
  if (n == 0) return 0;
  return (n + sum_rec(n - 1)) % MOD;
}

// 2. Top-Down DP: Time O(N), Space O(N)
ll sum_top_down(int n) {
  if (n == 0) return 0;
  if (dp[n] != -1) return dp[n];
  return dp[n] = (n + sum_top_down(n - 1)) % MOD;
}

// 3. Bottom-Up DP: Time O(N), Space O(N)
ll sum_bottom_up(int n) {
  dp[0] = 0;
  for (int i = 1; i <= n; ++i) {
    dp[i] = (dp[i - 1] + i) % MOD;
  }
  return dp[n];
}

// 4. Math Formula: Time O(1), Space O(1) -> Best for CP (works up to N <=
// 10^18)
ll sum_o1(ll n) {
  n %= MOD;
  ll inv2 = 500000004;  // Modular inverse of 2 under 1e9 + 7
  return (((n * (n + 1)) % MOD) * inv2) % MOD;
}

void solve() {
  ll n;
  if (!(cin >> n)) return;

  // cout << sum_rec(n) << endl;
  // cout << sum_top_down(n) << endl;
  // cout << sum_bottom_up(n) << endl;
  cout << sum_o1(n) << endl;
}

int main() {
  cin.tie(0)->sync_with_stdio(0);
  memset(dp, -1, sizeof(dp));

  int t = 1;
  // cin >> t;
  while (t--) {
    solve();
  }
  return 0;
}
