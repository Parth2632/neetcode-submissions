class Solution {
public:
    void helper(vector<int>& candidates, int target, int sum, vector<int>& res,
                vector<vector<int>>& diary, int i) {
        if (i == candidates.size()) {
            if (sum == target) diary.push_back(res);
            return;                      // FIX: return even when sum is wrong
        }
        if (candidates[i] + sum <= target) {   // FIX: candidates, not nums
            res.push_back(candidates[i]);
            helper(candidates, target, sum + candidates[i], res, diary, i + 1);
            res.pop_back();
        }
        // skipping: jump past every copy
        int prev = candidates[i];
        while (i < candidates.size() && candidates[i] == prev) {  // FIX: check i first
            i++;
        }
        helper(candidates, target, sum, res, diary, i);   // FIX: i, not i+1
    }

    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        sort(candidates.begin(), candidates.end());   // FIX: sort once, here
        vector<int> res;                              // FIX: was empty
        vector<vector<int>> diary;
        helper(candidates, target, 0, res, diary, 0);
        return diary;
    }
};