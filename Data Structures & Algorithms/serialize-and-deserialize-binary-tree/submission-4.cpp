
class Codec {
public:

    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        if (!root) return "N,";

        return to_string(root->val) + "," +
               serialize(root->left) +
               serialize(root->right);
    }

    // MISTAKE 1:
    // You used string& ss, but getline() needs an input stream.
    // CORRECTION: Use stringstream& ss so recursive calls
    // share the same stream position.
    TreeNode* build(stringstream& ss) {

        string x;

        // MISTAKE 2:
        // getline(ss, x, ",") is incorrect because:
        // a) ss must be a stream, not a string.
        // b) The delimiter must be a char ',' and not string ",".
        // CORRECTION:
        getline(ss, x, ',');

        if (x == "N") {
            return nullptr;
        }

        // MISTAKE 3:
        // new TreeNode(x) passes a string, but TreeNode expects int.
        // CORRECTION: stoi(x) converts string to integer.
        TreeNode* node = new TreeNode(stoi(x));

        node->left = build(ss);
        node->right = build(ss);

        return node;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {

        // MISTAKE 4:
        // You originally wrote build(data).
        // But build() expects stringstream&, not string&.
        // CORRECTION: Create a stringstream from data.
        stringstream ss(data);

        return build(ss);
    }
};
