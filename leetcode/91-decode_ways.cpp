#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	// Check if a 1 or 2 char substring is a valid code (1-26, no leading zero)
	bool verify(const string &s, int i, int len)
	{
		if (s[i] == '0')
			return false; // leading zero is always invalid

		if (len == 1)
			return true; // single non-zero digit: always valid (1-9)

		// two digits: valid only if the number is <= 26
		int num = (s[i] - '0') * 10 + (s[i + 1] - '0');
		return num <= 26;
	}

	int decode(const string &s, int i, std::unordered_map<int, int> &memo)
	{
		if (i == (int)s.size())
			return 1; // consumed all chars: 1 valid decoding path

		if (s[i] == '0')
			return 0; // current char is '0': dead end, can't decode

		if (memo.count(i))
			return memo[i];

		// take 1 digit, recurse on the rest
		int ways = decode(s, i + 1, memo);

		// take 2 digits (if in bounds and valid)
		if (i + 1 < (int)s.size() && verify(s, i, 2))
			ways += decode(s, i + 2, memo);

		return memo[i] = ways;
	}

	int numDecodings(string s)
	{
		std::unordered_map<int, int> memo;
		return decode(s, 0, memo);
	}

	// Bottom-up with full dp table (O(n) time, O(n) space) - easier to understand
	int numDecodingsTable(string s)
	{
		int n = s.size();

		// dp[i] = number of ways to decode s[i..n-1]
		vector<int> dp(n + 1, 0);

		dp[n] = 1; // base case: empty string has exactly 1 way to decode (do nothing)

		// fill right to left
		for (int i = n - 1; i >= 0; i--)
		{
			if (s[i] == '0')
			{
				dp[i] = 0; // '0' can't start any valid code, dead end
				continue;
			}

			dp[i] = dp[i + 1]; // always try taking 1 digit

			// also try taking 2 digits if in bounds and valid (10-26)
			if (i + 1 < n && verify(s, i, 2))
				dp[i] += dp[i + 2];
		}

		return dp[0]; // answer: ways to decode entire string
	}

	// Bottom-up iterative approach (O(n) time, O(1) space)
	int numDecodingsDP(string s)
	{
		int n = s.size();

		// dp[i] = number of ways to decode s starting at index i
		// We only need two variables since dp[i] depends on dp[i+1] and dp[i+2]
		int next2 = 1; // dp[n]   → empty string: 1 way (base case)
		int next1 = 0; // dp[n+1] → sentinel, initialised after first step

		// Fill right to left, starting from the last character
		for (int i = n - 1; i >= 0; i--)
		{
			int cur = 0;

			if (s[i] != '0') // dead end if current char is '0'
			{
				cur += next2; // take 1 digit → move to i+1

				// take 2 digits → move to i+2 (must be in bounds and valid)
				if (i + 1 < n && verify(s, i, 2))
					cur += next1;
			}

			// slide the window forward
			next1 = next2;
			next2 = cur;
		}

		return next2; // dp[0]: ways to decode the entire string
	}
};

int main()
{
	Solution soln;
	cout << soln.numDecodings("12")    << endl; // 2
	cout << soln.numDecodings("226")   << endl; // 3
	cout << soln.numDecodings("06")    << endl; // 0
	cout << soln.numDecodings("106")   << endl; // 1
	cout << soln.numDecodings("11106") << endl; // 2
	cout << "---" << endl;
	cout << soln.numDecodingsDP("12")    << endl; // 2
	cout << soln.numDecodingsDP("226")   << endl; // 3
	cout << soln.numDecodingsDP("06")    << endl; // 0
	cout << soln.numDecodingsDP("106")   << endl; // 1
	cout << soln.numDecodingsDP("11106") << endl; // 2
	return 0;
}
