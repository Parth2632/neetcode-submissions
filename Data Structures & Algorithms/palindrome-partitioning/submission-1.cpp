
class Solution {
public:
    bool valid(string& s, int left, int right) {
        while (left < right) {
            if (s[left] == s[right]) {
                left++;
                right--;
            }
            else {
                return false;
            }
        }
        return true;
    }

    void helper(string& s, vector<vector<string>>& diary,
                vector<string>& res, int start, int i) {

        if (i == s.size()) {
            if (start == i) {
                diary.push_back(res);
            }
            return;
        }

        if (valid(s, start, i)) {
            res.push_back(s.substr(start, i - start + 1));

            helper(s, diary, res, i + 1, i + 1);

            res.pop_back();
        }

        helper(s, diary, res, start, i + 1);
    }

    vector<vector<string>> partition(string s) {

        vector<vector<string>> diary;
        vector<string> res;

        helper(s, diary, res, 0, 0);

        return diary;
    }
};

