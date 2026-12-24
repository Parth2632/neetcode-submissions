class Solution {
public:
    TreeNode* findMin(TreeNode *root){
        while(root->left != NULL){
            root = root->left;
        }
        return root;
    }

    TreeNode* deleteNode(TreeNode* root, int key) {
        if(root == NULL){
            return root;
        }

        // FIX 1: If key is smaller, search the LEFT subtree.
        if(root->val > key){
            root->left = deleteNode(root->left, key);
        }
        // FIX 2: If key is larger, search the RIGHT subtree.
        else if(root->val < key){
            root->right = deleteNode(root->right, key);
        }
        else{
            // FIX 3: Check whether LEFT child is NULL, not non-NULL.
            // This handles both leaf nodes and nodes with only a right child.
            if(root->left == NULL){
                TreeNode* temp = root->right;
                delete root;
                return temp;
            }
            // Handles nodes with only a left child.
            else if(root->right == NULL){
                TreeNode* temp = root->left;
                delete root;
                return temp;
            }
            else{
                // Both children exist: find inorder successor.
                TreeNode* temp = findMin(root->right);
                root->val = temp->val;

                // Delete the original successor node.
                root->right = deleteNode(root->right, temp->val);
            }
        }

        return root;
    }
};