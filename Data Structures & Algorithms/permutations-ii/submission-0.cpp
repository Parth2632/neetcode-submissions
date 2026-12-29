class Solution {
public:
    void helper(vector<int>&nums, vector<int>&res, vector<vector<int>>&diary, vector<bool>&visited){
        if(res.size()==nums.size()){
            diary.push_back(res);
            return;
        }
        int prev = INT_MAX;
        for(int j=0; j<nums.size(); j++){
            if(visited[j]) continue;
            if(prev == nums[j]) continue;
            prev = nums[j];
            res.push_back(nums[j]);
            visited[j] = true;
            helper(nums,res,diary,visited);
            visited[j] = false;
            res.pop_back();
        }
    }
    vector<vector<int>> permuteUnique(vector<int>& nums) {
        sort(nums.begin(),nums.end());
        vector<int>res;
        vector<vector<int>>diary;
        vector<bool>visited(nums.size(),false);
        helper(nums,res,diary,visited);
        return diary;
    }
};