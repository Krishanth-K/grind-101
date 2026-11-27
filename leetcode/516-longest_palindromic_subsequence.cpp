#include <iostream>
#include <unordered_map>
#include <utility>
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
};
// bbbab

int main()
{
	Solution soln;
	return 0;
}
