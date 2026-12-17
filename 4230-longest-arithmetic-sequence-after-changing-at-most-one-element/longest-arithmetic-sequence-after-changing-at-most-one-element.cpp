
class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
        int n = nums.size();

        vector<int> left(n, 1), right(n, 1);

        // Step 1: Calculate longest arithmetic subarray ending at i
        left[1] = 2;

        for (int i = 2; i < n; i++) {
            if (nums[i] - nums[i - 1] ==
                nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }

        // Step 2: Calculate longest arithmetic subarray starting at i
        right[n - 2] = 2;

        for (int i = n - 3; i >= 0; i--) {
            if (nums[i + 1] - nums[i] ==
                nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }

        // Step 3: Find maximum possible length
        int ans = 1;

        for (int i = 0; i < n; i++) {
            ans = max(ans, left[i]);

            // Change element i and extend from left
            if (i > 0) {
                ans = max(ans, left[i - 1] + 1);
            }

            // Change element i and extend from right
            if (i < n - 1) {
                ans = max(ans, right[i + 1] + 1);
            }

            // Step 4: Try connecting both sides
            if (i > 0 && i < n - 1) {
                int gap = nums[i + 1] - nums[i - 1];

                if (gap % 2 == 0) {
                    int d = gap / 2;

                    int l = 1, r = 1;

                    if (i >= 2 &&
                        nums[i - 1] - nums[i - 2] == d) {
                        l = left[i - 1];
                    }

                    if (i + 2 < n &&
                        nums[i + 2] - nums[i + 1] == d) {
                        r = right[i + 1];
                    }

                    ans = max(ans, l + 1 + r);
                }
            }
        }

        return ans;
    }
};
