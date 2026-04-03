#include <bits/stdc++.h>
using namespace std;

long computeMaxPerformanceScore(int scaleFactor, vector<int> metrics) {
    int n = metrics.size();
    const long long NEG_INF = -2e18;

    // 3-state Kadane's:
    // dp0 = best subarray sum ending here, before the operated segment
    // dp1 = best subarray sum ending here, currently inside the operated segment
    // dp2 = best subarray sum ending here, after the operated segment ended
    auto solve = [&](auto getOpVal) -> long long {
        long long dp0 = 0, dp1 = NEG_INF, dp2 = NEG_INF;
        long long ans = NEG_INF;

        for (int i = 0; i < n; i++) {
            long long m = metrics[i];
            long long v = getOpVal(i);

            long long new_dp2 = max(dp1, dp2) + m;
            long long new_dp1 = max({(long long)0, dp0, dp1}) + v;
            long long new_dp0 = max((long long)0, dp0) + m;

            dp0 = new_dp0;
            dp1 = new_dp1;
            dp2 = new_dp2;

            ans = max(ans, max(dp1, dp2));
        }

        return ans;
    };

    long long ans_boost = solve([&](int i) -> long long {
        return (long long)metrics[i] * scaleFactor;
    });

    long long ans_norm = solve([&](int i) -> long long {
        return (long long)(metrics[i] / scaleFactor);
    });

    return (long)max(ans_boost, ans_norm);
}

int main() {
    {
        long r = computeMaxPerformanceScore(1, {-2, 3, -3, -1});
        cout << "Test 1: " << r << " (expected 3) " << (r == 3 ? "PASS" : "FAIL") << endl;
    }
    {
        long r = computeMaxPerformanceScore(2, {5, -3, -3, 2, 4});
        cout << "Test 2: " << r << " (expected 12) " << (r == 12 ? "PASS" : "FAIL") << endl;
    }
    {
        long r = computeMaxPerformanceScore(2, {-5, -3, -2, -1});
        cout << "Test 3: " << r << " (expected 0) " << (r == 0 ? "PASS" : "FAIL") << endl;
    }
    {
        long r = computeMaxPerformanceScore(2, {5});
        cout << "Test 4: " << r << " (expected 10) " << (r == 10 ? "PASS" : "FAIL") << endl;
    }
    {
        long r = computeMaxPerformanceScore(2, {-1});
        cout << "Test 5: " << r << " (expected 0) " << (r == 0 ? "PASS" : "FAIL") << endl;
    }
    {
        long r = computeMaxPerformanceScore(2, {4, -5, 5, -7, 1});
        cout << "Test 6: " << r << " (expected 10) " << (r == 10 ? "PASS" : "FAIL") << endl;
    }
    {
        long r = computeMaxPerformanceScore(1, {1, -2, 3});
        cout << "Test 7: " << r << " (expected 3) " << (r == 3 ? "PASS" : "FAIL") << endl;
    }
    {
        long r = computeMaxPerformanceScore(3, {1, 2, 3});
        cout << "Test 8: " << r << " (expected 18) " << (r == 18 ? "PASS" : "FAIL") << endl;
    }
    {
        long r = computeMaxPerformanceScore(10, {10, -100, 10});
        cout << "Test 9: " << r << " (expected 100) " << (r == 100 ? "PASS" : "FAIL") << endl;
    }

    // Brute-force validation
    cout << "\nBrute-force validation:" << endl;
    srand(42);
    int pass = 0, total = 5000;
    for (int t = 0; t < total; t++) {
        int n = rand() % 8 + 1;
        int sf = rand() % 5 + 1;
        vector<int> m(n);
        for (int i = 0; i < n; i++) m[i] = rand() % 21 - 10;

        long long best = LLONG_MIN;
        for (int l = 0; l < n; l++) {
            for (int r = l; r < n; r++) {
                for (int strat = 0; strat < 2; strat++) {
                    vector<long long> mod(n);
                    for (int i = 0; i < n; i++) {
                        if (i >= l && i <= r)
                            mod[i] = strat == 0
                                ? (long long)m[i] * sf
                                : (long long)(m[i] / sf);
                        else
                            mod[i] = m[i];
                    }
                    // Fixed Kadane's (no LLONG_MIN overflow)
                    long long cur = mod[0], mx = mod[0];
                    for (int i = 1; i < n; i++) {
                        cur = max(mod[i], cur + mod[i]);
                        mx = max(mx, cur);
                    }
                    best = max(best, mx);
                }
            }
        }

        long got = computeMaxPerformanceScore(sf, m);
        if (got == best) {
            pass++;
        } else {
            cout << "  FAIL: sf=" << sf << " m=[";
            for (int i = 0; i < n; i++) cout << (i ? "," : "") << m[i];
            cout << "] expected=" << best << " got=" << got << endl;
        }
    }
    cout << "  " << pass << "/" << total << " passed" << endl;

    return 0;
}
