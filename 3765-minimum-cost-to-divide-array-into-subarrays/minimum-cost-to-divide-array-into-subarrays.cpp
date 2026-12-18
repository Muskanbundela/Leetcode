class Solution {
public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {

        int n = nums.size();

        vector<long long> prefNum(n + 1, 0);
        vector<long long> prefCos(n + 1, 0);

        for (int i = 0; i < n; i++) {
            prefNum[i + 1] = prefNum[i] + nums[i];
            prefCos[i + 1] = prefCos[i] + cost[i];
        }

        vector<long long> dp(n + 1, LLONG_MAX);
        dp[0] = 0;
        for (int i = 1; i <= n; i++) {

            for (int j = 0; j < i; j++) {

                long long sumCost = prefCos[i] - prefCos[j];

                long long currentCost =
                    prefNum[i] * sumCost + k * (prefCos[n] - prefCos[j]);

                dp[i] = min(dp[i], dp[j] + currentCost);
            }
        }

        return dp[n];
    }
};