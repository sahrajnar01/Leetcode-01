class Solution {
    struct Line {
        long long m, c;
        long long eval(long long x) const {
            return m * x + c;
        }
    };

    struct LiChao {
        vector<long long> xs;
        vector<Line> tree;
        static constexpr long long INF = 4e18;

        LiChao(const vector<long long>& coords) : xs(coords) {
            int n = xs.size();
            tree.assign(4 * n, {0, INF});
        }

        void add(int node, int l, int r, Line nw) {
            int mid = (l + r) / 2;
            bool left = nw.eval(xs[l]) < tree[node].eval(xs[l]);
            bool m = nw.eval(xs[mid]) < tree[node].eval(xs[mid]);
            if (m) swap(tree[node], nw);
            if (l == r) return;
            if (left != m) add(node * 2, l, mid, nw);
            else add(node * 2 + 1, mid + 1, r, nw);
        }

        long long query(int node, int l, int r, int idx) const {
            long long res = tree[node].eval(xs[idx]);
            if (l == r) return res;
            int mid = (l + r) / 2;
            if (idx <= mid) return min(res, query(node * 2, l, mid, idx));
            return min(res, query(node * 2 + 1, mid + 1, r, idx));
        }

        void add(long long m, long long c) {
            add(1, 0, (int)xs.size() - 1, {m, c});
        }

        long long query(int idx) const {
            return query(1, 0, (int)xs.size() - 1, idx);
        }
    };

public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefNums(n + 1, 0), prefCost(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        vector<long long> coords = prefCost;
        sort(coords.begin(), coords.end());
        coords.erase(unique(coords.begin(), coords.end()), coords.end());

        auto getIdx = [&](long long x) {
            return (int)(lower_bound(coords.begin(), coords.end(), x) - coords.begin());
        };

        LiChao lct(coords);
        vector<long long> dp(n + 1, 0);

        for (int i = n - 1; i >= 0; --i) {
            long long suffixCost = prefCost[n] - prefCost[i];
            lct.add(-prefNums[i + 1], prefNums[i + 1] * prefCost[i + 1] + dp[i + 1]);
            dp[i] = lct.query(getIdx(prefCost[i])) + 1LL * k * suffixCost;
        }

        return dp[0];
    }
};





/*
class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = nums.size();
        vector<long long> prefNums(n + 1, 0), prefCost(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }

        const long long INF = 4e18;
        vector<long long> dp(n + 1, INF);
        dp[n] = 0;

        for (int i = n - 1; i >= 0; --i) {
            long long suffixCost = prefCost[n] - prefCost[i];
            for (int j = i; j < n; ++j) {
                long long firstCost = prefNums[j + 1] * (prefCost[j + 1] - prefCost[i]);
                long long splitPenalty = 1LL * k * suffixCost;
                dp[i] = min(dp[i], firstCost + splitPenalty + dp[j + 1]);
            }
        }

        return dp[0];
    }
};
*/