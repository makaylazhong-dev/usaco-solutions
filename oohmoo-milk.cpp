// USACO 2025 US Open, Gold Problem 3: OohMoo Milk
// Language: C++

#include <bits/stdc++.h>
#define int long long

using namespace std;

const int N = 1e5 + 10;
const int mod = 1e9 + 7;

int n, m, D;
int A, B, K;
int a[N], c[N];

bool check(int mid, int l, int K) {
    int cnt = D * K;
    for (int i = l; i <= n; ++i) {
        if (a[i] + D <= mid) {
            cnt -= D;
        }
        else if (a[i] <= mid) {
            cnt -= mid - a[i];
        }
    }
    if (cnt >= 0) {
        return 1;
    }
    else {
        return 0;
    }
}

int add(int x, int y) {
    return x + y >= mod ? x + y - mod : x + y;
}

signed main() {
    scanf("%lld%lld", &n, &D);
    scanf("%lld%lld", &A, &B);
    for (int i = 1; i <= n; ++i) {
        scanf("%lld", &a[i]);
    }
    sort(a + 1, a + n + 1);
    K = A - B;
    // int t = n - A;
    // for (int i = t + 1; i <= n; ++i) {
    //     a[i - t] = a[i];
    // }
    // n = n - t;
    int l = 0, r = 10000000000;
    while (l < r) {
        int mid = (l + r + 1) >> 1;
        if (check(mid, n - A + 1, K)) l = mid;
        else r = mid - 1;
    }
    int mid = l;
    int cnt = D * K;
    for (int i = n - A + 1; i <= n; ++i) {
        if (a[i] + D <= mid) {
            cnt -= D;
            a[i] += D;
        }
        else if (a[i] <= mid) {
            cnt -= mid - a[i];
            a[i] = mid;
            c[i] = 1;
        }
    }
    for (int i = n - A + 1; i <= n; ++i) {
        if (c[i] == 1 && cnt) {
            ++a[i];
            --cnt;
        }
    }
    int res = 0;
    for (int i = 1; i <= n; ++i) {
        res = add(res, 1ll * a[i] * a[i] % mod);
    }
    printf("%lld\n", res);
    return 0;
}