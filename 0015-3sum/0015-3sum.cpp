#include <vector>
#include <algorithm>
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        int left, right;
        vector<vector<int>> results;

        sort(nums.begin(), nums.end());

        for(int i=0; i<nums.size()-2; ++i){
            if (i>0 && nums[i]== nums[i-1])continue;
            left=i+1;
            right=nums.size()-1;
            while(left<right){
                int sum = nums[i]+ nums[left]+ nums[right];
                if (sum==0){
                    results.push_back({nums[i], nums[left], nums[right]});

                    //skip duplicates for 2nd and 3rd Elements.
                    while(left <right && nums[left]== nums[left+1]) left++;
                    while(left < right && nums[right] == nums[right-1]) right--;

                    left++;
                    right--;
                }else if(sum<0){
                    left++;
                }else { // for sum>0
                    right--;
                }
            }
         
        }
        return results;
    }
};