class Solution {
public:
    void helper(vector<int>& nums, vector<int>& res,
                vector<vector<int>>& diary, vector<bool>& visited) {

        if (res.size() == nums.size()) {
            diary.push_back(res);
            return;
        }

        for (int j = 0; j < nums.size(); j++) {

            if (!visited[j]) {

                res.push_back(nums[j]);
                visited[j] = true;

                helper(nums, res, diary, visited);

                res.pop_back();
                visited[j] = false;
            }
        }
    }

    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> diary;
        vector<int> res;
        vector<bool> visited(nums.size(), false);

        helper(nums, res, diary, visited);

        return diary;
    }
};

