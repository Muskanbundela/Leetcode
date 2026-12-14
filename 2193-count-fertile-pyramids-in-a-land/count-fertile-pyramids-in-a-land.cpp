class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {

        int n = grid.size();
        int m = grid[0].size();

        int ans = 0;

        auto count = [&](vector<vector<int>>& mat) {
            vector<vector<int>> dp(n, vector<int>(m, 0));

            for (int i = n - 1; i >= 0; i--) {
                for (int j = 0; j < m; j++) {
                    if (mat[i][j] == 0) {
                        continue;
                    }
                    if (i == n - 1) {
                        dp[i][j] = 1;
                    }

                    else if (j > 0 && j < m - 1 && dp[i + 1][j - 1] > 0 &&
                             dp[i + 1][j] > 0 && dp[i + 1][j + 1] > 0) {
                        dp[i][j] = 1 + min({dp[i + 1][j - 1], dp[i + 1][j - 1],
                                            dp[i + 1][j + 1]});
                    } else {
                        dp[i][j] = 1;
                    }
                    ans += dp[i][j] - 1;
                }
            }
        };

        count(grid);

        reverse(grid.begin(), grid.end());

        count(grid);
        return ans;
    }
};