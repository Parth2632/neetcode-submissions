class Solution {
public:
    void helper(vector<int>& nums, int target, int i, vector<int>& res,
                vector<vector<int>>& diary, int sum) {
        if (i == nums.size()) {
            if (sum == target) diary.push_back(res);
            return;
        }

        // take (only if it fits), stay at i
        if (sum + nums[i] <= target) {
            res.push_back(nums[i]);
            helper(nums, target, i, res, diary, sum + nums[i]);
            res.pop_back();
        }

        // skip (always), move to i+1
        helper(nums, target, i + 1, res, diary, sum);
    }

    vector<vector<int>> combinationSum(vector<int>& nums, int target) {
        vector<vector<int>> diary;
        vector<int> res;
        helper(nums, target, 0, res, diary, 0);
        return diary;
    }
};
