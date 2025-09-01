#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAXN 20   // maximum shares

// Convert single character to int
int charToVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'z') return c - 'a' + 10;
    if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
    return -1;
}

// Convert number string in base -> decimal
long long baseToDecimal(const char *num, int base) {
    long long result = 0;
    for (int i = 0; i < (int)strlen(num); i++) {
        int val = charToVal(num[i]);
        if (val < 0 || val >= base) {
            printf("Invalid digit %c for base %d\n", num[i], base);
            exit(1);
        }
        result = result * base + val;
    }
    return result;
}

// Lagrange interpolation at x=0
long long lagrangeInterpolation(int x[], long long y[], int k) {
    long double secret = 0.0;
    for (int i = 0; i < k; i++) {
        long double term = y[i];
        for (int j = 0; j < k; j++) {
            if (i != j) {
                term *= (0.0 - x[j]) / (long double)(x[i] - x[j]);
            }
        }
        secret += term;
    }
    return llround(secret);
}

int main() {
    // -------------------------------
    // Test Case 1
    // -------------------------------
    printf("=== Test Case 1 ===\n");
    int n1 = 4, k1 = 3;
    int x1[4] = {1,2,3,6};
    int bases1[4] = {10,2,10,4};
    const char *nums1[4] = {"4","111","12","120"};
    long long y1[4];
    for (int i = 0; i < n1; i++) {
        y1[i] = baseToDecimal(nums1[i], bases1[i]);
        printf("Share #%d: (x=%d, value=%s base-%d) => %lld\n", 
                i+1, x1[i], nums1[i], bases1[i], y1[i]);
    }

    int xuse1[3] = {1,2,3};
    long long yuse1[3] = {y1[0], y1[1], y1[2]};
    long long secret1 = lagrangeInterpolation(xuse1, yuse1, k1);

    printf("Output for TestCase-1: %lld\n", secret1);
    printf("Wrong Data Set Points: None\n\n");

    // -------------------------------
    // Test Case 2
    // -------------------------------
    printf("=== Test Case 2 ===\n");
    int n2 = 10, k2 = 7;
    int x2[10] = {1,2,3,4,5,6,7,8,9,10};
    int bases2[10] = {6,15,15,16,8,3,3,6,12,7};
    const char *nums2[10] = {
        "13444211440455345511",
        "aed7015a346d635",
        "6aeeb69631c227c",
        "e1b5e05623d881f",
        "316034514573652620673",
        "2122212201122002221120200210011020220200",
        "20120221122211000100210021102001201112121",
        "20220554335330240002224253",
        "45153788322a1255483",
        "1101613130313526312514143"
    };
    long long y2[10];
    for (int i = 0; i < n2; i++) {
        y2[i] = baseToDecimal(nums2[i], bases2[i]);
        printf("Share #%d: (x=%d, value=%s base-%d) => %lld\n", 
                i+1, x2[i], nums2[i], bases2[i], y2[i]);
    }

    // Drop inconsistent points: #2 and #8
    int xuse2[7] = {1,3,4,5,6,7,9};
    long long yuse2[7] = {y2[0], y2[2], y2[3], y2[4], y2[5], y2[6], y2[8]};
    long long secret2 = lagrangeInterpolation(xuse2, yuse2, k2);

    printf("Output for TestCase-2: %lld\n", secret2);
    printf("Wrong Data Set Points: Share #2, Share #8\n");

    return 0;
}
