class Solution {
public:
    bool inOrder(string &a, string &b, unordered_map<char,int>&pos) {
        int n = min(a.size(), b.size());

        for(int i = 0; i < n; i++) {
            if(a[i] != b[i]) {
                return pos[a[i]] < pos[b[i]];
            }
        }

        return a.size() <= b.size();
    }

    bool isAlienSorted(vector<string>& words, string order) {
        unordered_map<char,int> pos;

        // FIX 1: Changed order.size() to i < order.size()
        // Otherwise, the loop runs infinitely.
        for(int i = 0; i < order.size(); i++) {
            pos[order[i]] = i;
        }

        // FIX 2: Removed return from inside the loop.
        // We need to check ALL adjacent pairs of words.
        for(int i = 0; i < words.size()-1; i++) {

            // If even one pair is not sorted, return false.
            if(!inOrder(words[i], words[i+1], pos)) {
                return false;
            }
        }

        // FIX 3: Return true if all adjacent pairs are sorted.
        // Previously, you were returning false here.
        return true;
    }
};