class Solution {
public:
    void helper(string digits, string& ans, vector<string>& diary,
                unordered_map<char, string>& mp) {
        if (ans.size() == digits.size()) {
            diary.push_back(ans);
            return;
        }

        char digit = digits[ans.size()];   // the digit for THIS position
        string letters = mp[digit];

        for (char c : letters) {   // MISTAKE: you looped over all digits
            ans.push_back(c);      // MISTAKE: you pushed a whole string, mp[digits[i]]
            helper(digits, ans, diary, mp);
            ans.pop_back();
        }
        // MISTAKE: you had a second helper() call here.
        // ans was unchanged, so it recursed forever
    }

    vector<string> letterCombinations(string digits) {
        if (digits.empty()) return {};     // MISTAKE: missing, "" gave [""]

        unordered_map<char, string> mp = {
            {'2',"abc"}, {'3',"def"}, {'4',"ghi"}, {'5',"jkl"},
            {'6',"mno"}, {'7',"pqrs"}, {'8',"tuv"}, {'9',"wxyz"}
        };
        string ans;
        vector<string> diary;
        helper(digits, ans, diary, mp);
        return diary;
    }
};
