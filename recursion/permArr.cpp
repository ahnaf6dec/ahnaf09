#include <algorithm>  // For std::swap
#include <iostream>
#include <vector>

using namespace std;

// Recursive helper using in-place swapping and backtracking
void buildPermutations(int pos, vector<int>& nums,
                       vector<vector<int>>& result) {
  // Base Case: All positions have been fixed
  if (pos == nums.size()) {
    result.push_back(nums);
    return;
  }

  // Try placing every remaining element at index 'pos'
  for (int i = pos; i < nums.size(); i++) {
    swap(nums[pos], nums[i]);                  // Choose
    buildPermutations(pos + 1, nums, result);  // Explore
    swap(nums[pos], nums[i]);                  // Backtrack
  }
}

// Wrapper function to initialize state and return all permutations
vector<vector<int>> getPermutations(vector<int>& nums) {
  vector<vector<int>> result;
  buildPermutations(0, nums, result);
  return result;
}

// Helper function to display results
void printPermutations(const vector<vector<int>>& permutations) {
  cout << "Permutations (Total: " << permutations.size() << "):\n";
  for (const auto& perm : permutations) {
    cout << "[ ";
    for (int val : perm) {
      cout << val << " ";
    }
    cout << "]\n";
  }
}

int main() {
  vector<int> nums = {1, 2, 3};

  vector<vector<int>> allPermutations = getPermutations(nums);
  printPermutations(allPermutations);

  return 0;
}
