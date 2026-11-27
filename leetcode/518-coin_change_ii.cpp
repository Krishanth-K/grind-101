#include <climits>
#include <iostream>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

class Solution {

  public:
	// returns no of coins
	int minCoins(vector<int> &coins, vector<int> &dp, int remainingAmount)
	{
		if (remainingAmount <= 0)
			return 0;

		// if (dp.find(remainingAmount) != dp.end())
		if (dp[remainingAmount] != -1)
			return dp[remainingAmount];

		int minCoin = INT_MAX;
		for (const auto &coin : coins)
		{
			if (remainingAmount - coin >= 0)
			{
				int res = minCoins(coins, dp, remainingAmount - coin);

				// if res is intmax (means so solutions), skip it
				if (res != INT_MAX)
					minCoin = std::min(minCoin, 1 + res);
			}
		}

		// update dp
		dp[remainingAmount] = minCoin;

		// stays intmax if no solutions
		return minCoin;
	}

	int minCoinsBotUp(vector<int> &coins, int amount)
	{
		vector<int> dp(amount + 1, INT_MAX);

		dp[0] = 0;
		for (int amt = 1; amt <= amount; amt++)
		{
			for (const auto &coin : coins)
			{
				if (amt - coin >= 0 && dp[amt - coin] != INT_MAX)
					dp[amt] = std::min(dp[amt], 1 + dp[amt - coin]);
			}
		}

		return dp[amount];
	}

	int coinChange(vector<int> &coins, int amount)
	{
		int n = coins.size();

		// sort coins in ascending order
		// std::sort(coins.begin(), coins.end()); // (not needed for bottom
		// up approach)

		// holds (remAmt) -> min no of coins needed
		vector<int> dp(amount + 1, -1);

		// int numCoins = minCoins(coins, dp, amount);
		int numCoins = minCoinsBotUp(coins, amount);

		return numCoins == INT_MAX ? -1 : numCoins;
	}

	int change(int amount, vector<int> &coins)
	{
		// uses a modified version of coinChange
	}
};

int main()
{
	Solution soln;
	return 0;
}
