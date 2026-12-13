/* -----------------------------------------------------------
   In the name of Allah, the Most Gracious, the Most Merciful.
   Author : ahnaf09
   ----------------------------------------------------------- */
#include <bits/stdc++.h>
#define endl '\n'
using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;

const int MOD = 1e9 + 7;
const int MOD2 = 998244353;
const int INF = 1e9 + 5;
const ll LINF = 1e18 + 5;
const int MAXN = 2e5 + 5;
const int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
const int dx8[] = {-1, -1, -1, 0, 0, 1, 1, 1};
const int dy8[] = {-1, 0, 1, -1, 1, -1, 0, 1};

#ifdef DOFFLINE
#define debug(x) cerr << "[" << __LINE__ << "] " << #x << " = " << (x) << '\n'
#else
#define debug(x)
#endif
ll flr(ll a, ll b) { return a / b - ((a ^ b) < 0 && a % b); }
ll cil(ll a, ll b) { return a / b + ((a ^ b) >= 0 && a % b); }

void Solve() {
  // Write your solution here
}

int main() {
  cin.tie(0)->sync_with_stdio(0);
  int tc = 1;
  cin >> tc;
  while (tc-- > 0) Solve();
  return 0;
}
