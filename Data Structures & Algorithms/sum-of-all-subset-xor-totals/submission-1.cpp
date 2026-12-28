class Solution {
public:
    int helper(vector<int>&nums,int i,int xr){
        if(i==nums.size()){
            return xr;
        }
        int include = helper(nums,i+1,xr^nums[i]); //include
        int exclude = helper(nums,i+1,xr); //exclude
        return include + exclude;
    }
    int subsetXORSum(vector<int>& nums) {
        vector<int>res;
        return helper(nums,0,0);
    }
};