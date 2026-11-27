#include <iostream>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	int lengthOfLIS(vector<int> &nums)
	{
		int n = nums.size();

		// dp[x] holds the max increasing subsequence ending at index x
		vector<int> dp(n, 1);

		dp[0] = 1;

		for (int i = 1; i < n; i++)
		{
			for (int j = i - 1; j >= 0; j--)
			{
				if (nums[i] > nums[j])
				{
					dp[i] = std::max(dp[j] + 1, dp[i]);
				}
			}
		}

		int ans = 0;
		for (const auto &a : dp)
			ans = std::max(ans, a);

		return ans;
	}
};

int main()
{
	Solution soln;
	return 0;
}
