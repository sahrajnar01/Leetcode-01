// 1. Follow-Up Code 1: Return Start and End Indices of the Maximum Consecutive 1s Segment
// Uses std::pair<int, int> ({startIdx, endIdx}) and returns {-1, -1} when the array contains no 1s.
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    pair<int, int> maxConsecutiveOnesIndices(const vector<int>& nums) {
        int count = 0;
        int maxCount = 0;
        int currentStart = -1;
        int bestStart = -1;
        int bestEnd = -1;

        for (size_t i = 0; i < nums.size(); ++i) {
            if (nums[i] == 1) {
                if (count == 0) {
                    currentStart = static_cast<int>(i);
                }
                ++count;
                if (maxCount < count) {
                    maxCount = count;
                    bestStart = currentStart;
                    bestEnd = static_cast<int>(i);
                }
            } else {
                count = 0;
                currentStart = -1;
            }
        }

        return {bestStart, bestEnd}; // Returns {-1, -1} if no 1s exist
    }
};
