class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        if(nums.empty()){
            return 0;
        }
        size_t write =1;
        for(size_t read =1; read< nums.size(); ++read){
            if(nums[read] != nums[read-1]){
                nums[write]=nums[read];
                ++write;
            }
        }
        return static_cast<int> (write);
    }
};