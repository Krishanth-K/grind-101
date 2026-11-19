#include <iostream>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	bool canJump(vector<int> &nums)
	{
		int n = nums.size();
		int maxReachableCell = 0;
		for (int i = 0; i < n; i++)
		{
			if (i > maxReachableCell)
				return false;
			maxReachableCell = std::max(maxReachableCell, i + nums[i]);
		}

		return true;
	}
};

int main()
{
	Solution soln;
	return 0;
}
