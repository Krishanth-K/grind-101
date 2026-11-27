#include <iostream>
#include <vector>
using std::vector;

class Solution {
  public:
	int uniquePathsWithObstacles(vector<vector<int>> &obstacleGrid)
	{
		int m = obstacleGrid.size();
		int n = obstacleGrid[0].size();

		if (obstacleGrid[0][0] == 1 || obstacleGrid[m - 1][n - 1] == 1)
			return 0;

		vector<vector<int>> dp(m, vector<int>(n, 0));
		dp[0][0] = 1;

		// init first row
		for (int j = 1; j < n; j++)
			dp[0][j] = obstacleGrid[0][j] == 1 ? 0 : dp[0][j - 1];

		// init first col
		for (int i = 1; i < m; i++)
			dp[i][0] = obstacleGrid[i][0] == 1 ? 0 : dp[i - 1][0];

		for (int i = 1; i < m; i++)
			for (int j = 1; j < n; j++)
				dp[i][j] = obstacleGrid[i][j] == 1 ? 0 : dp[i - 1][j] + dp[i][j - 1];

		return dp[m - 1][n - 1];
	}
};

int main()
{
	Solution soln;
	return 0;
}
