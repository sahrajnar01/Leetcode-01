class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int insertPos = 0;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            if (nums[i] != 0) {
                if (i != insertPos) {
                    swap(nums[insertPos], nums[i]);
                }
                ++insertPos;
            }
        }
    }
};