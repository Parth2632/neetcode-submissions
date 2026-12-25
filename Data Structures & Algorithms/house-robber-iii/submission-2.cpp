class Solution {
public:
    pair<int,int> dfs(TreeNode* root) {
        if (!root) {
            return {0, 0};
        }

        auto left = dfs(root->left);
        auto right = dfs(root->right);

        // Rob current node: children cannot be robbed
        int take = root->val + left.second + right.second;

        // Skip current node: children can be robbed or skipped
        int skip = max(left.first, left.second)
                 + max(right.first, right.second);

        return {take, skip};
    }

    int rob(TreeNode* root) {
        auto ans = dfs(root);
        return max(ans.first, ans.second);
    }
};