class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        return sumSubarrayMax(nums) - sumSubarrayMin(nums);
    }

private:
    long long sumSubarrayMax(const vector<int>& nums) {
        int n = nums.size();
        long long total = 0;
        stack<int> st;

        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.top()] <= nums[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                int right = i;
                long long count = 1LL * (mid - left) * (right - mid);
                total += count * nums[mid];
            }
            st.push(i);
        }
        return total;
    }

    long long sumSubarrayMin(const vector<int>& nums) {
        int n = nums.size();
        long long total = 0;
        stack<int> st;

        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.top()] >= nums[i])) {
                int mid = st.top();
                st.pop();
                int left = st.empty() ? -1 : st.top();
                int right = i;
                long long count = 1LL * (mid - left) * (right - mid);
                total += count * nums[mid];
            }
            st.push(i);
        }
        return total;
    }
};
