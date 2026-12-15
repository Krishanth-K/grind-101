#include <algorithm>
#include <iostream>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	int house_rob_1(const vector<int> &nums)
	{
		int n = nums.size();

		vector<int> dp(n, 0);

		dp[0] = nums[0];
		if (n > 1)
			dp[1] = std::max(dp[0], nums[1]);

		for (int i = 2; i < n; i++)
		{
			dp[i] = std::max(dp[i - 1], dp[i - 2] + nums[i]);
		}
		return dp[n - 1];
	}

	int rob(vector<int> &nums)
	{
		// run normal house robber twice - once without first house and once
		// without the last house as both first and last cant be included
		// together

		int n = nums.size();
		if (n == 0)
			return 0;
		if (n < 2)
			return *std::max_element(nums.begin(), nums.end());

		return std::max(house_rob_1(vector<int>(nums.begin(), nums.end() - 1)),
		                house_rob_1(vector<int>(nums.begin() + 1, nums.end())));
	}
};

int main()
{
	Solution soln;
	return 0;
}
