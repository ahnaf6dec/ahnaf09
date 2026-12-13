#include <bits/stdc++.h>
using namespace std;

int lowerBound(const vector<int>& a, int t) {
  int left = 0, right = (int)a.size();
  int ans = right;

  while (left < right) {
    int mid = left + ((right - left) >> 1);

    if (a[mid] >= t) {
      ans = mid;
      right = mid;
    } else {
      left = mid + 1;
    }
  }
  return ans;
}

int upperBound(const vector<int>& a, int t) {
  int left = 0;
  int right = (int)a.size();
  int ans = right;

  while (left < right) {
    int mid = left + ((right - left) >> 1);
    if (a[mid] > t) {
      ans = mid;
      right = mid;
    } else {
      left = mid + 1;
    }
  }
  return ans;
}

int main() {
  int n, q;
  cin >> n >> q;
  vector<int> a(n);
  for (int i = 0; i < n; ++i) {
    cin >> a[i];
  }

  sort(a.begin(), a.end());

  for (int i = 1; i <= q; ++i) {
    int m;
    cin >> m;
    int lb = lowerBound(a, m);
    int ub = upperBound(a, m);

    if (lb < n) {
      cout << "First element >= m is at index " << lb << " (Value: " << a[lb]
           << ")\n";
    } else {
      cout << "No element >= m exists.\n";
    }

    if (ub < n) {
      cout << "First element > m is at index " << ub << " (Value: " << a[ub]
           << ")\n";
    } else {
      cout << "No element > m exists.\n";
    }

    cout << m << " appears " << (ub - lb) << " time(s)\n";
    cout << "-------------------\n";
  }

  return 0;
}

/**
 *    author:  ahnaf09
 **/