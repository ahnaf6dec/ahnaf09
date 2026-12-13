#include <bits/stdc++.h>
#define endl '\n'
using namespace std;
using ll = long long;

const int MAXN = 1e6 + 5;
const int MOD = 1e9 + 7;

ll dp[MAXN];

// 1. Naive Recursion: Time O(2^N), Space O(N)
ll fib_rec(int n) {
  if (n <= 1) return n;
  return fib_rec(n - 1) + fib_rec(n - 2);
}

// 2. Top-Down DP: Time O(N), Space O(N)
ll fib_top_down(int n) {
  if (n <= 1) return n;
  if (dp[n] != -1) return dp[n];
  return dp[n] = (fib_top_down(n - 1) + fib_top_down(n - 2)) % MOD;
}

// 3. Bottom-Up DP: Time O(N), Space O(N)
ll fib_bottom_up(int n) {
  if (n <= 1) return n;
  dp[0] = 0;
  dp[1] = 1;
  for (int i = 2; i <= n; ++i) {
    dp[i] = (dp[i - 1] + dp[i - 2]) % MOD;
  }
  return dp[n];
}

// 4. Space-Optimized DP: Time O(N), Space O(1)
ll fib_o1(int n) {
  if (n <= 1) return n;
  ll prev2 = 0, prev1 = 1;
  for (int i = 2; i <= n; ++i) {
    ll cur = (prev1 + prev2) % MOD;
    prev2 = prev1;
    prev1 = cur;
  }
  return prev1;
}

void solve() {
  int n;
  if (!(cin >> n)) return;

  // cout << fib_rec(n) << endl;
  // cout << fib_top_down(n) << endl;
  // cout << fib_bottom_up(n) << endl;
  cout << fib_o1(n) << endl;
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
