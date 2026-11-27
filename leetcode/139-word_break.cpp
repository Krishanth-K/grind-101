#include <iostream>
#include <unordered_map>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	bool helper(string &s, int i,
	            std::unordered_map<int, vector<string>> &wordList,
	            vector<int> &dp)
	{
		if (i == s.size())
			return true;
		if (i > s.size())
			return false;

		// return dp
		if (dp[i] != -1)
			return dp[i];

		// for a length len, check if the substr of size len match matches any
		// word of that len
		for (const auto &[len, words] : wordList)
		{
			for (const auto &word : words)
			{
				string substr = s.substr(i, len);
				if (substr == word)
				{
					bool res = helper(s, i + len, wordList, dp);
					if (res)
					{
						dp[i] = 1;
						return true;
					}
				}
			}
		}

		dp[i] = 0;

		return false;
	}

	bool wordBreak(string s, vector<string> &wordDict)
	{
		int n = s.size();

		// dp[i] says that if the string upto index i is breakable
		// -1 -> unvisited, 0 -> false, 1 -> true
		vector<int> dp(n + 1, -1);

		// maps len -> {dict words with len}
		std::unordered_map<int, vector<string>> map;

		for (const auto &word : wordDict)
		{
			int len = word.size();
			if (map.find(len) == map.end())
				map[len] = {};

			map[len].push_back(word);
		}

		return helper(s, 0, map, dp);
	}
};

int main()
{
	Solution soln;
	return 0;
}
