#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // prereq[v] stores a bitmask of all nodes u that must come before v
        vector<int> prereq(n, 0);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            prereq[v] |= (1 << u);
        }

        int totalMasks = 1 << n;
        // Initialize with -1 to indicate unreachable states
        vector<int> dp(totalMasks, -1);
        dp[0] = 0;

        for (int mask = 0; mask < totalMasks; ++mask) {
            if (dp[mask] == -1) continue;

            // Next node placed will be at 1-based position: popcount(mask) + 1
            int pos = __builtin_popcount(mask) + 1;

            for (int v = 0; v < n; ++v) {
                // If v is not yet placed AND all prerequisites of v are in mask
                if (((mask >> v) & 1) == 0 && (mask & prereq[v]) == prereq[v]) {
                    int nextMask = mask | (1 << v);
                    dp[nextMask] = max(dp[nextMask], dp[mask] + score[v] * pos);
                }
            }
        }

        return dp[totalMasks - 1];
    }
};