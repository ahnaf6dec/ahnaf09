#include <iostream>
#include <vector>

using namespace std;

// Recursive helper using backtracking
void buildSubsets(const vector<int>& nums, int index, vector<int>& current,
                  vector<vector<int>>& result) {
  if (index == nums.size()) {
    result.push_back(current);
    return;
  }

  // Pick the current element
  current.push_back(nums[index]);
  buildSubsets(nums, index + 1, current, result);

  // Backtrack and skip the current element
  current.pop_back();
  buildSubsets(nums, index + 1, current, result);
}

// Wrapper function to initialize state and return the power set
vector<vector<int>> getPowerSet(const vector<int>& nums) {
  vector<vector<int>> result;
  vector<int> current;
  buildSubsets(nums, 0, current, result);
  return result;
}

// Helper function to display results
void printPowerSet(const vector<vector<int>>& powerSet) {
  cout << "Power Set (Total subsets: " << powerSet.size() << "):\n";
  for (const auto& subset : powerSet) {
    cout << "{ ";
    for (int val : subset) {
      cout << val << " ";
    }
    cout << "}\n";
  }
}

int main() {
  vector<int> nums = {1, 2, 3, 4, 11};

  vector<vector<int>> powerSet = getPowerSet(nums);
  printPowerSet(powerSet);

  return 0;
}
