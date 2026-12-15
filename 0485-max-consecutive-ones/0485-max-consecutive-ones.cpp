class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int count =0;
        int maxCount=0;
        for(size_t i=0; i< nums.size(); ++i){
            if(nums[i]==1){
                ++count;
                if(maxCount < count){
                    maxCount=count;
                }
            }
            else{
                count=0;
            }
        }
        return maxCount;
    }
};