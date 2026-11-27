#include <iostream>
#include <unordered_map>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	bool isPalindrome(const string &s, int lo, int hi)
	{
		// s = process(s);
		int n = s.size();

		while (lo < hi)
		{
			if ((s[lo]) != (s[hi]))
				return false;

			lo++;
			hi--;
		}

		return true;
	}

	bool validPalindrome(string s)
	{
		int n = s.size();
		int lo = 0, hi = n - 1;

		while (lo < hi)
		{
			if (s[lo] != s[hi])
				return (isPalindrome(s, lo + 1, hi)) ||
				       (isPalindrome(s, lo, hi - 1));

			lo++;
			hi--;
		}
		return true;
	}
};

int main()
{
	Solution soln;
	return 0;
}
