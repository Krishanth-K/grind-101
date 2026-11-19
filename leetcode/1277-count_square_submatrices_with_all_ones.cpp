#include <iostream>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	int countSquares(vector<vector<int>> &matrix)
	{
		int m = matrix.size();
		int n = matrix[0].size();
		// dp[i][j] = max side length of square ending at (i, j) as bottom-right corner.
		// A square of size k at (i, j) also contributes exactly k squares (sizes 1..k).
		vector<vector<int>> dp = vector(matrix.begin(), matrix.end());

		for (int i = 1; i < m; i++)
		{
			for (int j = 1; j < n; j++)
			{
				if (dp[i][j] == 0)
					continue;

				// Limited by the bottleneck among top-left, left, and top neighbors
				dp[i][j] = std::min(dp[i - 1][j - 1],
				                    std::min(dp[i][j - 1], dp[i - 1][j])) +
				           1;
			}
		}

		// Sum of all dp[i][j] gives the total number of square submatrices
		int ans = 0;
		for (int i = 0; i < m; i++)
		{
			for (int j = 0; j < n; j++)
				ans += dp[i][j];
		}

		return ans;
	}
};

int main()
{
	Solution soln;
	return 0;
}
