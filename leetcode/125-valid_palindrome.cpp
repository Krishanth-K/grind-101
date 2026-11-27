#include <cctype>
#include <iostream>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {
  public:
	string process(string s)
	{
		string res;
		for (const auto &e : s)
		{
			if (!std::isalnum(e))
				continue;

			res.push_back(tolower(e));
		}

		return res;
	}

	bool isPalindrome(string s)
	{
		// s = process(s);
		int n = s.size();
		int lo = 0, hi = n - 1;

		while (lo < hi)
		{
			while (lo < n && !isalnum(s[lo]))
				lo++;

			while (hi >= 0 && !isalnum(s[hi]))
				hi--;

			if (lo >= hi)
				break;

			if (tolower(s[lo]) != tolower(s[hi]))
				return false;

			lo++;
			hi--;
		}

		return true;
	}
};

int main()
{
	Solution soln;
	string s = ",.";
	cout << soln.isPalindrome(s);
	return 0;
}
