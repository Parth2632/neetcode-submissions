class Solution {
public:
    int maxDepth(TreeNode *root){
        if(root == NULL){
            return 0;
        }

        int left = maxDepth(root->left);
        int right = maxDepth(root->right);

        return max(left, right) + 1;
    }

    bool isBalanced(TreeNode* root) {
        if(root == NULL){
            return true;
        }

        if(abs(maxDepth(root->left) - maxDepth(root->right)) > 1){
            return false;
        }

        return isBalanced(root->left) && isBalanced(root->right);
    }
};