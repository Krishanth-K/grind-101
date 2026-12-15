#include <algorithm>
#include <climits>
#include <iostream>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	int solve(vector<int> &nums, vector<vector<int>> &dp, int k, int idx = 0,
	          int capability = 0)
	{
		int n = nums.size();

		// found a possibility -> leaf node
		if (k == 0)
			return capability;

		// invalid possibility
		if (idx >= n && k > 0)
			return INT_MAX;

		// if (dp[idx][k] != -1)
		// 	return dp[idx][k];

		// choose the current house (skip the next)
		int choose_capability = std::max(nums[idx], capability);
		int skip_capability = capability;

		return std::min(
		    solve(nums, dp, k - 1, idx + 2, choose_capability), // choose
		    solve(nums, dp, k, idx + 1, skip_capability)        // skip
		);

		// // going up -> accumulating min capabilities from each leaf node
		// dp[idx][k] = std::min(
		//     solve(nums, dp, k - 1, idx + 2, choose_capability), // choose
		//     solve(nums, dp, k, idx + 1, skip_capability)        // skip
		// );
		//
		// return dp[idx][k];
	}

	bool isPossible(vector<int> &nums, int &k, int &cap)
	{
		int count = 0;
		for (int i = 0; i < nums.size(); i++)
		{
			if (nums[i] <= cap)
			{
				count++;
				i++; // skip the next house
			}
		}

		return count >= k;
	}

	int minCapability(vector<int> &nums, int k)
	{
		// find all possible ways of choosing exactly k non-adjacent houses
		// then find the min value of all capabilities,
		// where capability is the max value of the k non-adjacent houses

		// q1: how to find all possible k non-adjacent houses?
		// bitmask? no
		// brute force => n^k, bad
		//
		// can be broken into subproblems -> yes.
		// each house, 2 options => rob or not. if robbing, k--, else skip
		// if after reaching the end of array k>0 -> invalid possibility
		// if a valid possibility, return its capability
		// finally return the min of those capabilities

		// this works, but subproblems depend on tha larger problem (not
		// independent, needs capability param to be passed down)

		// --- RECURSION ---
		// int n = nums.size();
		// vector<vector<int>> dp(n + 1, vector<int>(k + 1, -1));
		// return solve(nums, dp, k);

		// --- BINARY SEARCH METHOD ---
		// "Can the robber complete his job (rob at least k non-adjacent houses)
		// without ever stealing from a house worth more than X?"
		// That is a yes/no question. You still want the minimum capability, and
		// the plan is to find the smallest X for which the answer is YES.

		// The pattern is NO NO NO NO YES YES YES YES. (for increasing values
		// for cap)
		// we have to find the first YES

		int lo = *std::min_element(nums.begin(), nums.end());
		int hi = *std::max_element(nums.begin(), nums.end());

		while (lo < hi)
		{
			int mid = lo + (hi - lo) / 2;

			if (isPossible(nums, k, mid))
				hi = mid;
			else
				lo = mid + 1;
		}

		return lo;
	}
};

int main()
{
	Solution soln;
	return 0;
}
