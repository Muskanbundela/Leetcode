class Solution {
public:
    vector<int> arrayChange(vector<int>& nums,
                            vector<vector<int>>& operations) {
        vector<int> ans;
        int n = nums.size();

        unordered_map<int, int> mp;
        for (int i = 0; i < n; i++) {
            mp[nums[i]] = i;
        }

        for (auto it : operations) {
            int oldVal = it[0];
            int newVal = it[1];

            int idx = mp[oldVal];
            nums[idx] = newVal;

            mp.erase(oldVal);
            mp[newVal] = idx;
        }
        return nums;
    }
};