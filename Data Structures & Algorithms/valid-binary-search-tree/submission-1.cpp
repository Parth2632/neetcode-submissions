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
    bool dfs(TreeNode *root, int low, int high){
        if(!root){
            return true;
        }
        if(low >= root->val || high <= root->val){
            return false;
        }
        return dfs(root->left,low,root->val) && dfs(root->right,root->val,high);
    }
    bool isValidBST(TreeNode* root) {
        if(!root){
            return true;
        }
        return dfs(root,INT_MIN,INT_MAX);
    }
};
