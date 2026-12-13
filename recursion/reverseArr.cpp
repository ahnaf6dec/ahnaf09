#include <bits/stdc++.h>
#define endl '\n'
using namespace std;
using ll = long long;

const int MAXN = 2005;
int dp[MAXN][MAXN];

// 1. General Recursion: Time O(N), Space O(N)
bool is_pal_rec(const string& s, int l, int r) {
  if (l >= r) return true;
  if (s[l] != s[r]) return false;
  return is_pal_rec(s, l + 1, r - 1);
}

// 2. Top-Down DP (Useful when answering multiple substring queries): Time
// O(N^2), Space O(N^2)
int is_pal_dp(const string& s, int l, int r) {
  if (l >= r) return 1;
  if (dp[l][r] != -1) return dp[l][r];
  if (s[l] != s[r]) return dp[l][r] = 0;
  return dp[l][r] = is_pal_dp(s, l + 1, r - 1);
}

// 3. Iterative Two-Pointer: Time O(N), Space O(1) -> Best for single check
bool is_pal_iter(const string& s) {
  int l = 0, r = (int)s.size() - 1;
  while (l < r) {
    if (s[l] != s[r]) return false;
    l++;
    r--;
  }
  return true;
}

void solve() {
  string s;
  if (!(cin >> s)) return;

  int n = s.size();

  // cout << (is_pal_rec(s, 0, n - 1) ? "YES" : "NO") << endl;

  // For Top-Down DP (reset dp per string):
  // for (int i = 0; i < n; ++i) fill(dp[i], dp[i] + n, -1);
  // cout << (is_pal_dp(s, 0, n - 1) ? "YES" : "NO") << endl;

  cout << (is_pal_iter(s) ? "YES" : "NO") << endl;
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
