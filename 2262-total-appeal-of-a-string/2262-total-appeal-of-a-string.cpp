class Solution {
public:
    long long appealSum(string s) {
        long long last[26];
        for (int c = 0; c < 26; ++c) last[c] = -1;

        long long cur = 0;
        long long ans = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            int c = s[i] - 'a';
            cur += (i - last[c]);
            last[c] = i;
            ans += cur;
        }
        return ans;
    }
};


