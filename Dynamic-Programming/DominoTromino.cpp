#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int numTilings(int n) {
        const long long MOD = 1'000'000'007LL;

        if (n == 0) return 1;
        if (n == 1) return 1;
        if (n == 2) return 2;

        // dp[i] = number of ways to tile a 2 x i board.
        vector<long long> dp(n + 1, 0);

        dp[0] = 1;
        dp[1] = 1;
        dp[2] = 2;

        for (int i = 3; i <= n; ++i) {
            dp[i] = (2LL * dp[i - 1] + dp[i - 3]) % MOD;
        }

        return static_cast<int>(dp[n]);
    }
};

/*
LeetCode 790 submission:
- Copy the Solution class into LeetCode.
- The platform provides the ListNode-style harness; no main() is needed.

Optional local test:
int main() {
    Solution sol;
    for (int n = 1; n <= 5; ++n) {
        cout << "n = " << n << " -> " << sol.numTilings(n) << '\n';
    }
    return 0;
}
*/
