class Solution {
public:
    void helper(vector<int>&nums, int i, vector<vector<int>>&diary, vector<int>&res){
        if(i==nums.size()){
            diary.push_back(res);
            return;
        }
        //include
        res.push_back(nums[i]);
        helper(nums,i+1,diary,res);
        res.pop_back();

        //exclude
        helper(nums,i+1,diary,res);
    }
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>>diary;
        vector<int>res;
        helper(nums,0,diary,res);
        return diary;
    }
};
