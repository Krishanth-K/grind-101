// prob: https://leetcode.com/problems/climbing-stairs-ii/description/

#include <climits>
#include <cmath>
#include <iostream>
#include <unordered_map>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	int climbStairs(int n, vector<int> &costs)
	{
		// dp[i] = min cost to reach step i
		vector<int> dp(n + 1, INT_MAX);
		dp[0] = 0;
		int minPrevCost;

		for (int i = 1; i <= n; i++)
		{
			minPrevCost = INT_MAX;
			for (int j = 1; j <= 3; j++)
			{
				if (i - j >= 0)
					minPrevCost = std::min(minPrevCost, dp[i - j] + (j * j));
			}
			dp[i] = costs[i - 1] + minPrevCost;
		}

		return dp[n];
	}
};

int main()
{
	Solution soln;
	return 0;
}
