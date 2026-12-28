class Solution {
public:
    void helper(vector<int>& nums, vector<int>& res, int i,
                vector<vector<int>>& diary, int k) {
        if (res.size() == k) {              // FIX: count PICKED, not i
            diary.push_back(res);
            return;
        }
        if (i == nums.size()) return;       // FIX: ran out of numbers

        res.push_back(nums[i]);             // include
        helper(nums, res, i + 1, diary, k);
        res.pop_back();

        helper(nums, res, i + 1, diary, k); // exclude
    }
    vector<vector<int>> combine(int n, int k) {
        vector<int> nums;
        for (int i = 1; i <= n; i++) nums.push_back(i);
        vector<int> res;
        vector<vector<int>> diary;          // FIX: no &
        helper(nums, res, 0, diary, k);
        return diary;
    }
};