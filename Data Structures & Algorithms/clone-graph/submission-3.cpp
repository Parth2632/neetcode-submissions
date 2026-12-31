class Solution {
public:
    // FIX 1: & added, so every call shares the SAME notebook
    Node *clone(Node *root, unordered_map<Node*,Node*> &mp){
        if(!root) return NULL;                    // empty graph
        if(mp.count(root)) return mp[root];       // already copied: return that copy

        Node *copy = new Node(root->val);         // new node, no neighbours yet
        mp[root] = copy;                          // save BEFORE the loop, stops infinite recursion

        for(auto nei: root->neighbors){           // FIX 2: neighbors, not neighbour
            copy->neighbors.push_back(clone(nei, mp));   // FIX 3: pass mp too
        }
        return copy;
    }
    Node* cloneGraph(Node* node) {
        unordered_map<Node*, Node*> mp;           // original → copy
        return clone(node, mp);
    }
};