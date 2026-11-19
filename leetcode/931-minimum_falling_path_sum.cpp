#include <climits>
#include <iostream>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	int minFallingPathSum(vector<vector<int>> &matrix)
	{
		int n = matrix.size();
		vector<vector<int>> dp(n, vector<int>(n, 0));

		for (int i = 0; i < n; i++)
			dp[0][i] = matrix[0][i];

		for (int i = 1; i < n; i++)
		{
			for (int j = 0; j < n; j++)
			{
				int minPath = INT_MAX;

				// find min path from top
				for (int k = -1; k <= 1; k++)
				{
					if (j + k >= 0 && j + k < n)
						minPath = std::min(minPath, dp[i - 1][j + k]);
				}

				dp[i][j] = matrix[i][j] + minPath;
			}
		}

		int minResult = INT_MAX;
		for (int i = 0; i < n; i++)
			minResult = std::min(minResult, dp[n - 1][i]);

		return minResult;
	}
};

int main()
{
	Solution soln;
	return 0;
}
