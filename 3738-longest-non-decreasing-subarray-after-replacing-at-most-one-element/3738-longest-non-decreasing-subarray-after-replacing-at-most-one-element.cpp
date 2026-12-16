class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        if (n <= 2)
            return n;

        vector<int> pref(n, 1), suff(n, 1);
        // 1. Longest non-decreasing subarray ending at i
        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                pref[i] = pref[i - 1] + 1;
            }
        }

        // 2. Longest non-decreasing subarray starting at i
        for(int i=n-2; i>=0; --i){
            if(nums[i] <= nums[i+1]){
                suff[i]=suff[i+1]+1;
            }
        }

        // Base  case:0 replacements needed
        int ans= *max_element(pref.begin(), pref.end() );
        // 3. Try replacing nums[i] for every index i
        for(int i=0; i<n; ++i){
            //Extend left sub-array by 1
            if( i>0){
                ans=max(ans, pref[i-1]+1); 
            }
            // Extend right subarray by 1
            if (i < n - 1) {
                ans = max(ans, suff[i + 1] + 1);
            }
            // Bridge left and right subarrays if values allow
            if (i > 0 && i < n - 1 && nums[i - 1] <= nums[i + 1]) {
                ans = max(ans, pref[i - 1] + 1 + suff[i + 1]);
            }
        }
        return ans;
    }
};