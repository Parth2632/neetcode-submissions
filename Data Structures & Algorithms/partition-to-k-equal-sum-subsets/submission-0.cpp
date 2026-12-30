class Solution {
public:
    bool helper(vector<int>&nums, int k, int partition, vector<int>&partitions, int i ){
        if(i==nums.size()){
            return true;
        }
        for(int j=0; j<k; j++){
            if(partitions[j] + nums[i] > partition) continue;
            partitions[j] += nums[i];
            if(helper(nums,k,partition,partitions, i+1)){
                return true;
            }
            partitions[j] -= nums[i];
            if(partitions[j]==0) break;
        }
        return false;
    }
    bool canPartitionKSubsets(vector<int>& nums, int k) {
        int sum = 0;
        for(int i=0; i<nums.size(); i++){
            sum += nums[i];
        }
        if(sum%k!=0){
            return false;
        }    
        int partition = sum/k;
        sort(nums.rbegin(),nums.rend()); //sorted in descending order
        if(nums[0] > partition){
            return false;
        }
        vector<int>partitions(k,0);
        return helper(nums,k,partition,partitions,0);

    }
};