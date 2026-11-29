class Solution {
public:
    int manDist(vector<vector<int>>& points, int p1, int p2) {
        return abs(points[p1][0] - points[p2][0]) +
               abs(points[p1][1] - points[p2][1]);
    }
    int minCostConnectPoints(vector<vector<int>>& points) {

        int n = points.size();
        // PQ -> min heap
        priority_queue<pair<int, int>, vector<pair<int, int>>,
                       greater<pair<int, int>>>
            pq;

        vector<bool> mstSet(n, false); // visited

        int minCost = 0;

        pq.push({0, 0}); //{wt , node}

        while (pq.size() > 0) {

            auto p = pq.top(); // point in PQ
            pq.pop();

            int wt = p.first;
            int node = p.second;

            // check whether node is vis or not
            //  if already vis then continue
            if (mstSet[node])
                continue;

            // if not vis then mark it as true  and include cost int ans

            mstSet[node] = true;

            minCost += wt;

            // process all unvisited neighbors
            for (int i = 0; i < n; i++) {
                if (!mstSet[i]) {
                    int edgeWt = manDist(points, node, i);
                    pq.push({edgeWt, i});
                }
            }
        }

        return minCost;
    }
};