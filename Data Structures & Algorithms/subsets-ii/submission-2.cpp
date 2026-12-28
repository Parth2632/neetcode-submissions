class Solution {
public:
    void helper(vector<int>& nums, vector<int>& res,
                vector<vector<int>>& diary, int i) {
        if (i == nums.size()) {
            diary.push_back(res);
            return;
        }
        // include
        res.push_back(nums[i]);
        helper(nums, res, diary, i + 1);
        res.pop_back();

        // exclude
        int prev = nums[i];                          // FIX: declare int
        while (i < nums.size() && prev == nums[i]) { // FIX: check i first
            i++;
        }
        helper(nums, res, diary, i);
    }

    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        sort(nums.begin(), nums.end());              // FIX: sort once
        vector<int> res;                             // FIX: was empty
        vector<vector<int>> diary;
        helper(nums, res, diary, 0);
        return diary;
    }
};