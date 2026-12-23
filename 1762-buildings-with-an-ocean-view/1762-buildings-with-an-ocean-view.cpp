class Solution {
public:
    vector<int> findBuildings(vector<int>& heights) {
        vector<int> ans;
        int max_right = 0;
        for (int i = static_cast<int>(heights.size()) - 1; i >= 0; --i) {
            if (heights[i] > max_right) {
                ans.push_back(i);
                max_right = heights[i];
            }
        }
        reverse(ans.begin(), ans.end());
        return ans;
    }
};
