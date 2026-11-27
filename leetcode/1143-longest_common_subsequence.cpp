#include <iostream>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	int findSubseq(string &a, string &b, int i, int j, vector<vector<int>> &dp)
	{
		// three choices:
		// increment both, increment i, increment j

		// recurrance relation:
		// dp[i][j] = {
		//          0,                                 if i == n or j == m
		//          1 + func(i+1, j+1)                 if a[i] == b[j]
		//          max( func(i, j+1), func(i+1, j) )  if a[i] != b[j]
		// }

		// base case
		if (i >= a.size() || j >= b.size())
			return 0;

		if (dp[i][j] != -1)
			return dp[i][j];

		int res;
		if (a[i] == b[j])
		{
			res = 1 + findSubseq(a, b, i + 1, j + 1, dp);
		}
		else
			res = std::max(findSubseq(a, b, i, j + 1, dp),
			               findSubseq(a, b, i + 1, j, dp));

		dp[i][j] = res;
		return res;
	}

	int findSubseqBotUp(string &a, string &b, int i, int j)
	{
		int n = a.size();
		int m = b.size();

		vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

		for (int i = n - 1; i >= 0; i--)
		{
			for (int j = m - 1; j >= 0; j--)
			{
				if (a[i] == b[j])
					dp[i][j] = 1 + dp[i + 1][j + 1];
				else
					dp[i][j] = std::max(dp[i][j + 1], dp[i + 1][j]);
			}
		}

		return dp[0][0];
	}

	// in the bot up method, we only access the current row, and the next row
	// so use only them
	// replace dp[i] with curr and dp[i + 1] with next
	int findSubseqBotUpOptimised(string &a, string &b)
	{
		int n = a.size();
		int m = b.size();

		vector<int> curr(m + 1, 0);
		vector<int> next(m + 1, 0);
		// vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

		for (int i = n - 1; i >= 0; i--)
		{
			for (int j = m - 1; j >= 0; j--)
			{
				if (a[i] == b[j])
					curr[j] = 1 + next[j + 1];
				else
					curr[j] = std::max(curr[j + 1], next[j]);
			}

			std::swap(next, curr);
		}

		// next contains the final result after the final iteration
		return next[0];
	}

	int thaapa(string &text1, string &text2)
	{
		int n = text1.length();
		vector<int> dp(n, 0);

		int l = 0;

		for (char c : text2)
		{
			int curlength = 0;
			for (int i = 0; i < dp.size(); i++)
			{
				if (curlength < dp[i])
				{
					curlength = dp[i];
				}
				else if (c == text1[i])
				{
					dp[i] = curlength + 1;
					l = std::max(l, curlength + 1);
				}
			}
		}

		return l;
	}

	int longestCommonSubsequence(string text1, string text2)
	{
		int n = text1.size();
		int m = text2.size();

		// vector<vector<int>> dp(n, vector<int>(m, -1));
		// int res = findSubseq(text1, text2, 0, 0, dp);

		int res = findSubseqBotUpOptimised(text1, text2);
		// int res = thaapa(text1, text2);
		return res;
	}
};

int main()
{
	Solution soln;
	return 0;
}
