class Solution {
public:
    void dfs(int i, int j, vector<vector<bool>>& vis, vector<vector<int>>& land,
             int& maxRow, int& maxCol) {
        int n = land.size();
        int m = land[0].size();
        if (i < 0 || j < 0 || i >= n || j >= m || vis[i][j] ||
            land[i][j] == 0) {
            return;
        }
        vis[i][j] = true;
        maxRow = max(maxRow, i);
        maxCol = max(maxCol, j);
        dfs(i - 1, j, vis, land, maxRow, maxCol);
        dfs(i, j + 1, vis, land, maxRow, maxCol);
        dfs(i + 1, j, vis, land, maxRow, maxCol);
        dfs(i, j - 1, vis, land, maxRow, maxCol);
    }
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int n = land.size();
        int m = land[0].size();

        vector<vector<bool>> vis(n, vector<bool>(m, false));
        vector<vector<int>> ans;

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                int maxRow = i;
                int maxCol = j;
                if (land[i][j] == 1 && !vis[i][j]) {
                    dfs(i, j, vis, land, maxRow, maxCol);

                    ans.push_back({i, j, maxRow, maxCol});
                }
            }
        }

        return ans;
    }
};