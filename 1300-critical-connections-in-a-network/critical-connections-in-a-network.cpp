
class Solution {
public:
    int time;
    vector<int> dt, low;

    void dfs(int u, int parU, vector<vector<int>>& adj,
             vector<vector<int>>& CC) {

        // Assign discovery time and initialize low time
        dt[u] = low[u] = ++time;

        // Traverse all neighbours of current node
        for (int i = 0; i < adj[u].size(); i++) {

            int v = adj[u][i];

            // CASE 1: Neighbour is not visited
            if (dt[v] == -1) {

                // Explore the neighbour using DFS
                dfs(v, u, adj, CC);

                // Update low[u] using the lowest reachable
                // discovery time from v's subtree
                low[u] = min(low[u], low[v]);

                // BRIDGE CONDITION:
                // If v cannot reach u or any ancestor of u
                // through a back edge, then (u, v) is a bridge
                if (low[v] > dt[u]) {
                    CC.push_back({u, v});
                }
            }

            // CASE 2: Neighbour is already visited
            // Ignore the parent because the parent edge
            // should not be treated as a back edge
            else if (v != parU) {

                // Back edge found: update low using
                // discovery time of the visited neighbour
                low[u] = min(low[u], dt[v]);
            }
        }
    }

    vector<vector<int>> criticalConnections(
        int n, vector<vector<int>>& connections) {

        // STEP 1: Create adjacency list
        vector<vector<int>> adj(n);

        for (int i = 0; i < connections.size(); i++) {

            int u = connections[i][0];
            int v = connections[i][1];

            // Undirected graph: add both directions
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        // STEP 2: Initialize timer and arrays
        time = 0;

        // -1 means the node has not been visited
        dt.assign(n, -1);
        low.assign(n, -1);

        // Stores all bridges
        vector<vector<int>> bridges;

        // STEP 3: Run DFS for every unvisited node
        // This also handles disconnected components
        for (int i = 0; i < n; i++) {

            if (dt[i] == -1) {
                dfs(i, -1, adj, bridges);
            }
        }

        // STEP 4: Return all critical connections
        return bridges;
    }
};
