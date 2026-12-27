class Solution {
public:
    vector<int> rearrangeArray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        vector<int> ans(n);
        int posIdx = 0, negIdx = 1;

        for (int x : nums) {
            if (x > 0) {
                ans[posIdx] = x;
                posIdx += 2;
            } else {
                ans[negIdx] = x;
                negIdx += 2;
            }
        }
        return ans;
    }
};

// //Alternative.
// class Solution {
// public:
//     vector<int> rearrangeArray(vector<int>& nums) {
//         int n= nums.size();
//         vector<int> posArray, negArray;
//         for(int i=0; i<n; ++i){
//             if(nums[i]>0){
//                 posArray.push_back(nums[i]);
//             }else{
//                 negArray.push_back(nums[i]);
//             }
//         }
//         int j=0, i=0;
//         while(j < n/2 && i < n){

//             nums[i]=posArray[j];
//             nums[i+1]=negArray[j];
//             j++;
//             i+=2;
//         }
//         return nums;
//     }
// };