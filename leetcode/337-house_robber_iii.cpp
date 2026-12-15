#include <iostream>
#include <queue>
#include <vector>
using std::cout, std::endl, std::vector, std::string;

struct TreeNode
{
	int val;
	TreeNode *left;
	TreeNode *right;
	TreeNode() : val(0), left(nullptr), right(nullptr) {}
	TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
	TreeNode(int x, TreeNode *left, TreeNode *right)
	    : val(x), left(left), right(right)
	{
	}
};

class Solution {
  public:
	void print(vector<int> vec)
	{
		for (auto a : vec)
			cout << a << ", ";
		cout << endl;
	}

	struct Result
	{
		// max amount if the current node is robbed
		int rob_node = 0;

		// max amount if the current node is skipped
		int skip_node = 0;
	};

	Result solve(TreeNode *root)
	{
		if (!root)
			return {};

		Result left = solve(root->left);
		Result right = solve(root->right);

		// rob root node, also take sum of skip values for children
		int rob = root->val + (left.skip_node + right.skip_node);

		// skip root node. each child node is independent of root.
		// so take max from each child, and add them both
		int skip = std::max(left.rob_node, left.skip_node) +
		           std::max(right.rob_node, right.skip_node);

		return {rob, skip};
	}

	int rob(TreeNode *root)
	{
		// return two numbers at each node
		// (max amount if i *rob* this node, max amount if i *skip* this node)
		// solve(node) --> (rob_node_amount, skip_node_amount)
		//
		// so answer becomes solve(node) -> (rob_root_amt, skip_root_amt);

		Result res = solve(root);
		return std::max(res.skip_node, res.rob_node);
	}
};

int main()
{
	Solution soln;
	return 0;
}
