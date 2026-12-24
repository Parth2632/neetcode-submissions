class Solution {
public:
    int ans = 0;

    int maxDepth(TreeNode* root) {
        if(root == NULL) {
            return 0;
        }

        int left = maxDepth(root->left);
        int right = maxDepth(root->right);

        return max(left, right) + 1;
    }

    int diameterOfBinaryTree(TreeNode* root) {
        if(root == NULL) {
            return 0;
        }

        int leftHeight = maxDepth(root->left);
        int rightHeight = maxDepth(root->right);

        ans = max(ans, leftHeight + rightHeight);

        diameterOfBinaryTree(root->left); //i forgot regarding the traversal remember that 
        diameterOfBinaryTree(root->right);

        return ans;
    }
};
