class Solution {
public:
    vector<int> parent, rank;

    // find ultimate parent using path compression
    int find(int x) {
        if (parent[x] == x) {
            return x;
        }
        return parent[x] = find(parent[x]);
    }
    // connect two components using union by rank
    void unionByRank(int a, int b) {
        int parA = find(a);
        int parB = find(b);

        // already in the same component
        if (parA == parB) {
            return;
        }
        if (rank[parA] < rank[parB]) {
            parent[parA] = parB;
        } else if (rank[parA] > rank[parB]) {
            parent[parB] = parA;
        } else {
            parent[parB] = parA;
            rank[parA]++;
        }
    }
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();

        parent.resize(n);
        rank.resize(n, 0);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
        // step1:build connected components
        for (auto& p : pairs) {
            unionByRank(p[0], p[1]);
        }
        // step2: group characters by components
        unordered_map<int, vector<char>> mp;

        for (int i = 0; i < n; i++) {
            int par = find(i);
            mp[par].push_back(s[i]);
        }

        // step3: sort characters in every  component
        for (auto& it : mp) {
            sort(it.second.begin(), it.second.end(), greater<char>());
        }

        // step4: reconstruct the smallest string
        for (int i = 0; i < n; i++) {
            int par = find(i);

            s[i] = mp[par].back();
            mp[par].pop_back();
        }
        return s;
    }
};