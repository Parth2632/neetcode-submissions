class Solution {
public:
    void helper(string s, vector<string>& diary, vector<string>& res,
                unordered_set<string>& dict, int i, int start) {
        if (i == s.size()) {
            if (i == start) {               // nothing left
                string sentence;            // MISTAKE: build ONE string first
                for (auto& x : res) {
                    sentence += x + " ";    // MISTAKE: you pushed ' ' and x into diary
                }
                sentence.pop_back();        // MISTAKE: pop the string, not diary
                diary.push_back(sentence);
            }
            return;
        }
        string piece = s.substr(start, i - start + 1);

        // include
        if (dict.count(piece)) {
            res.push_back(piece);
            helper(s, diary, res, dict, i + 1, i + 1);
            res.pop_back();
        }
        // exclude
        helper(s, diary, res, dict, i + 1, start);   // MISTAKE: had (start, i+1)
    }

    vector<string> wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        vector<string> diary;
        vector<string> res;                       // MISTAKE: res was missing
        helper(s, diary, res, dict, 0, 0);        // MISTAKE: Dict, wrong order
        return diary;                             // MISTAKE: don't pop an answer
    }
};