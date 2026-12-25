class Solution {
public:
    TreeNode* build(vector<int>& preorder,
                    int low,
                    int high,
                    int& preIndex,
                    unordered_map<int,int>& pos) {

        // No elements left in the current subtree
        if (low > high) {
            return nullptr;
        }

        // Preorder gives us the next root (Root -> Left -> Right)
        int val = preorder[preIndex++];
        TreeNode* root = new TreeNode(val);

        // mid is the root's index in the inorder array
        int mid = pos[root->val];

        // low to mid-1 belongs to the left subtree
        root->left = build(preorder, low, mid - 1, preIndex, pos);

        // mid+1 to high belongs to the right subtree
        root->right = build(preorder, mid + 1, high, preIndex, pos);

        return root;
    }

    TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {

        // Store each inorder value and its index
        unordered_map<int,int> pos;

        for (int i = 0; i < inorder.size(); i++) {
            pos[inorder[i]] = i;
        }

        // Preorder index must start at 0
        int preIndex = 0;

        return build(preorder, 0, inorder.size() - 1, preIndex, pos);
    }
};