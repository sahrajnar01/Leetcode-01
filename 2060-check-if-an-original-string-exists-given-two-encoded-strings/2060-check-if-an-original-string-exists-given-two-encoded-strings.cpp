class Solution {
public:
    bool visited[41][41][2001];

    bool possiblyEquals(string s1, string s2) {
        memset(visited, false, sizeof(visited));
        return dfs(s1, s2, 0, 0, 0);
    }

private:
    bool dfs(const string& s1, const string& s2, int i, int j, int diff) {
        int n = s1.size(), m = s2.size();
        if (i == n && j == m) {
            return diff == 0;
        }
        if (visited[i][j][diff + 1000]) {
            return false;
        }
        visited[i][j][diff + 1000] = true;

        // 1. Expand digits in s1
        if (i < n && isdigit(s1[i])) {
            int num = 0;
            for (int k = i; k < n && isdigit(s1[k]); ++k) {
                num = num * 10 + (s1[k] - '0');
                if (dfs(s1, s2, k + 1, j, diff + num)) {
                    return true;
                }
            }
            return false;
        }

        // 2. Expand digits in s2
        if (j < m && isdigit(s2[j])) {
            int num = 0;
            for (int k = j; k < m && isdigit(s2[k]); ++k) {
                num = num * 10 + (s2[k] - '0');
                if (dfs(s1, s2, i, k + 1, diff - num)) {
                    return true;
                }
            }
            return false;
        }

        // 3. s1 is ahead with wildcards; consume a character from s2
        if (diff > 0) {
            return j < m && dfs(s1, s2, i, j + 1, diff - 1);
        }

        // 4. s2 is ahead with wildcards; consume a character from s1
        if (diff < 0) {
            return i < n && dfs(s1, s2, i + 1, j, diff + 1);
        }

        // 5. diff == 0; literal characters must match
        return i < n && j < m && s1[i] == s2[j] && dfs(s1, s2, i + 1, j + 1, 0);
    }
};