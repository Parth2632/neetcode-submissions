/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
public:
    int ans = INT_MIN;
    int dfs(TreeNode *root){
        if(!root){
            return 0;
        }
        int left = dfs(root->left);
        int right = dfs(root->right);

        // three cases 
        int alone = root->val;
        int oneSide = root->val + max(left, right);
        int turnHere = root->val + left + right;
        int goUp = max(alone,oneSide);
        ans = max(ans, max(goUp,turnHere));
        return goUp;
    }
    int maxPathSum(TreeNode* root) {
        if(!root){
            return 0;
        }
        dfs(root);
        return ans;
    }
};
