#include <algorithm>
#include <iostream>
#include <unordered_map>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	// returns the longest panlindrome within [lo, hi]
	int longestPalindrome(string &s, int lo, int hi, vector<vector<int>> &dp)
	{
		if (lo > hi)
			return 0;
		if (lo == hi)
			return 1;

		if (dp[lo][hi] != -1)
			return dp[lo][hi];

		int size = 0;
		if (s[lo] == s[hi])
			size = 2 + longestPalindrome(s, lo + 1, hi - 1, dp);

		else
			size = std::max(longestPalindrome(s, lo + 1, hi, dp),
			                longestPalindrome(s, lo, hi - 1, dp));

		dp[lo][hi] = size;
		return size;
	}

	int longestPalindromeSubseq(string s)
	{
		int n = s.size();
		int lo = 0, hi = n - 1;

		// stores the largest palindrome size in range [i][j];
		vector<vector<int>> dp(n, vector<int>(n, -1));

		return longestPalindrome(s, lo, hi, dp);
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

	// uses the longest common subsequence method
	int LCSMethod(string &s)
	{
		string sRev = string(s.rbegin(), s.rend());
		return longestCommonSubsequence(s, sRev);
	}

	int maxProduct(string s)
	{
		// generate all possible bitmasks (twice -> inner and outer loop)
		// calcualte the & of both masks => if zero then both are disjoint
		// calculate the maximum possible palindromic subsequence for each
		// find the product of their lengths and store it

		int n = s.size();
		int maxProdLength = 0;
		std::unordered_map<int, int> LPSofMask;

		for (int i = 0; i < (1 << n); i++)
		{
			string substr = "";
			for (int k = 0; k < n; k++)
			{
				if ((i & (1 << k)))
					substr.push_back(s[k]);
			}
			// LPSofMask[i] = longestPalindromeSubseq(substr);
			LPSofMask[i] = LCSMethod(substr);
		}

		for (auto &[key1, value1] : LPSofMask)
		{
			for (auto &[key2, value2] : LPSofMask)
			{
				if ((key1 & key2) == 0)
					maxProdLength = std::max(maxProdLength, value1 * value2);
			}
		}
		return maxProdLength;
	}
};

int main()
{
	Solution soln;
	string s = "accbcaxxcxx";
	cout << soln.maxProduct(s);
	return 0;
}
