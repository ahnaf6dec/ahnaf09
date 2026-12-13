#include <bits/stdc++.h>
#define endl '\n'
using namespace std;
using ll = long long;

const int MAXN = 1e6 + 5;
const int MOD = 1e9 + 7;

ll dp[MAXN];

// 1. Naive Recursion: Time O(N), Space O(N)
ll fact_rec(int n) {
  if (n <= 1) return 1;
  return (1LL * n * fact_rec(n - 1)) % MOD;
}

// 2. Top-Down DP: Time O(N), Space O(N)
ll fact_top_down(int n) {
  if (n <= 1) return 1;
  if (dp[n] != -1) return dp[n];
  return dp[n] = (1LL * n * fact_top_down(n - 1)) % MOD;
}

// 3. Bottom-Up DP: Time O(N), Space O(N)
ll fact_bottom_up(int n) {
  dp[0] = 1;
  for (int i = 1; i <= n; ++i) {
    dp[i] = (1LL * i * dp[i - 1]) % MOD;
  }
  return dp[n];
}

// 4. Space-Optimized Iterative: Time O(N), Space O(1)
ll fact_o1(int n) {
  ll ans = 1;
  for (int i = 2; i <= n; ++i) {
    ans = (ans * i) % MOD;
  }
  return ans;
}

void solve() {
  int n;
  if (!(cin >> n)) return;

  // cout << fact_rec(n) << endl;
  // cout << fact_top_down(n) << endl;
  // cout << fact_bottom_up(n) << endl;
  cout << fact_o1(n) << endl;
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
