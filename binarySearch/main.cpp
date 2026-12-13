// raw binary search implementation
#include <bits/stdc++.h>
using namespace std;
#define endl '\n'

using ll = long long;

const int MOD = 1e9 + 7;
const int MOD2 = 998244353;
const ll INF = 1e18;

int binarySearch(const vector<int>& a, int x) {
  int left = 0, right = (int)a.size() - 1;
  while (left <= right) {
    int mid = left + ((right - left) >> 1);
    if (a[mid] == x) {
      return mid;
    } else if (a[mid] < x) {
      left = mid + 1;
    } else {
      right = mid - 1;
    }
  }
  return -1;
}

int main() {
  cin.tie(0)->sync_with_stdio(0);
  int n, q;
  cin >> n >> q;
  vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    cin >> a[i];
  }
  sort(a.begin(), a.end());
  for (int i = 1; i <= q; ++i) {
    int t;
    cin >> t;
    int res = binarySearch(a, t);
    cout << (res != -1 ? "YES\n" : "NO\n");
  }

  return 0;
}

/**
 *    author:  ahnaf09
 **/