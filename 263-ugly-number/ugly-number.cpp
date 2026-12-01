class Solution {
public:
    bool isUgly(int n) {
        if (n <= 0) {
            return false;
        }
        if (n == 1) {
            return true;
        }


        for (long long i = 2; i  <= n/i; i++) {
            while (n % i == 0) {
                if (i > 5) {
                    return false;
                }
                n = n / i;
            }
        }

        if (n > 1 && n > 5) {
            return false;
        }
        return true;
    }
};