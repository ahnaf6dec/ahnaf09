#include <algorithm>  // For std::swap
#include <iostream>
#include <unordered_set>
#include <vector>

using namespace std;

// Recursive helper that prunes duplicate choices at each position
void buildUniquePermutations(int pos, vector<int>& nums,
                             vector<vector<int>>& result) {
  // Base Case: All positions have been filled
  if (pos == nums.size()) {
    result.push_back(nums);
    return;
  }

  // Tracks values already placed at index 'pos' in this recursive frame
  unordered_set<int> used;

  for (int i = pos; i < nums.size(); i++) {
    // Skip if this value has already been tried at index 'pos'
    if (used.count(nums[i])) {
      continue;
    }

    used.insert(nums[i]);      // Mark value as used at this level
    swap(nums[pos], nums[i]);  // Choose
    buildUniquePermutations(pos + 1, nums, result);  // Explore
    swap(nums[pos], nums[i]);                        // Backtrack
  }
}

// Wrapper function to initialize state and return unique permutations
vector<vector<int>> getUniquePermutations(vector<int>& nums) {
  vector<vector<int>> result;
  buildUniquePermutations(0, nums, result);
  return result;
}

// Helper function to display results
void printPermutations(const vector<vector<int>>& permutations) {
  cout << "Unique Permutations (Total: " << permutations.size() << "):\n";
  for (const auto& perm : permutations) {
    cout << "[ ";
    for (int val : perm) {
      cout << val << " ";
    }
    cout << "]\n";
  }
}

int main() {
  vector<int> nums = {1, 1, 2};

  vector<vector<int>> uniquePerms = getUniquePermutations(nums);
  printPermutations(uniquePerms);

  return 0;
}
