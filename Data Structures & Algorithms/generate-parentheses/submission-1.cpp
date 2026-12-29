class Solution {
public:
    bool valid(int open, int close, int n) {       // your idea, unchanged
        if (open < close || open > n || close > n) return false;
        return true;
    }
    void helper(vector<string>& diary, string res, int n, int open, int close) {
        if (!valid(open, close, n)) return;        // FIX: return, no loop
        if (res.size() == 2 * n) {                 // FIX: 2*n characters
            diary.push_back(res);
            return;
        }
        res.push_back('(');
        helper(diary, res, n, open + 1, close);
        res.pop_back();

        res.push_back(')');
        helper(diary, res, n, open, close + 1);
        res.pop_back();
    }
    vector<string> generateParenthesis(int n) {
        vector<string> diary;
        string res;
        helper(diary, res, n, 0, 0);
        return diary;
    }
};