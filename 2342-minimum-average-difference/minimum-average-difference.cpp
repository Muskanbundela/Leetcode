class Solution {
public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();

        vector<long long> prefix(n);
        vector<long long> suffix(n);

        prefix[0] = nums[0];

        for(int i = 1; i < n; i++) {
            prefix[i] = prefix[i-1] + nums[i];
        }

        suffix[n-1] = nums[n-1];

        for(int i = n-2; i >= 0; i--) {
            suffix[i] = nums[i] + suffix[i+1];
        }

        long long mini = LLONG_MAX;
        int ans = 0;

        for(int i = 0; i < n; i++) {

            long long leftAvg = prefix[i] / (i+1);

            long long rightAvg = 0;

            if(i != n-1) {
                rightAvg = suffix[i+1] / (n-i-1);
            }

            long long diff = abs(leftAvg - rightAvg);

            if(diff < mini) {
                mini = diff;
                ans = i;
            }
        }

        return ans;
    }
};