#include <iostream>
#include <numeric>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	bool solve(vector<int> &nums, vector<vector<bool>> &dp, int idx = 0,
	           int sumLeft = 0, int sumRight = 0)
	{
		int n = nums.size();

		if (idx >= n)
			return (sumLeft == sumRight) && (sumLeft != 0);

		if (!dp[idx][sumLeft])
			return false;

		// two possibilities for current element:
		// 1. add to left subset
		// 2. add to right subset
		dp[idx][sumLeft] =
		    (solve(nums, dp, idx + 1, sumLeft + nums[idx], sumRight) ||
			 solve(nums, dp, idx + 1, sumLeft, sumRight + nums[idx]));

		return dp[idx][sumLeft];
	}

	bool canPartition(vector<int> &nums)
	{
		int n = nums.size();
		int arrSum = std::accumulate(nums.begin(), nums.end(), 0);

		// early exit
		// if the sum is odd (which is not possible if two subsets have equal
		// sums)
		if (arrSum % 2 != 0)
			return false;

		// brute force:
		// find all possible pair of subsets and return if their sums are equal

		// dp:
		// dp[idx, sumLeft]
		//
		// ex: take array [1, 1, 2].
		// After taking the two ones and reaching idx = 2, the possible sums are
		// (1, 1) and (2, 0) and (0, 2)
		// Would all return the same answer? no. so a 1d dp with just idx fails
		// since we have reached idx = 2, knowing only sumLeft is enough to
		// calcualte sumRight, (1 + 1 - sumleft)
		vector<vector<bool>> dp(n, vector<bool>(arrSum + 1, true));

		return solve(nums, dp);
	}
};

int main()
{
	Solution soln;
	return 0;
}
