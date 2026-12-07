// USACO 2025 US Open, Gold Problem 1: Moo Decomposition
// Language: C++

#include <bits/stdc++.h>
#define ll long long
#define int long long

using namespace std;

const int N = 1e6 + 10;
const int mod = 1e9 + 7;
int K, n;
ll m;
char s[N];
int inv[N], fac[N], ifac[N];

int add(int x, int y) {
    return x + y >= mod ? x + y - mod : x + y;
}

int qpow(int a, ll b = mod - 2) {
    int res = 1;
    while (b) {
        if (b & 1) res = 1ll * res * a % mod;
        a = 1ll * a * a % mod;
        b >>= 1;
    }
    return res;
}

int C(int n, int m) {
    if (n < m || m < 0) return 0;
    return 1ll * fac[n] * ifac[m] % mod * ifac[n - m] % mod;
}

signed main() {
    scanf("%lld%lld%lld", &K, &n, &m);
    scanf("%s", s + 1);
    fac[0] = inv[1] = fac[1] = ifac[0] = ifac[1] = 1;
    for (int i = 2; i <= n; ++i) {
        fac[i] = 1ll * fac[i - 1] * i % mod;
        inv[i] = 1ll * (mod - mod / i) * inv[mod % i] % mod;
        ifac[i] = 1ll * ifac[i - 1] * inv[i] % mod;
    }
    int cnt = 0;
    int res = 1;
    for (int i = n; i; --i) {
        if (s[i] == 'O') {
            ++cnt;
        }
        else {
            cnt -= K;
            if (cnt < 0) {
                res = 0;
            }
            else {
                res = 1ll * res * C(cnt + K, K) % mod;
                // printf("%d %d %d\n", i, cnt + K, K);
            }
        }
    }
    if (cnt != 0) {
        puts("0");
        return 0;
    }
    res = qpow(res, m);
    printf("%lld\n", res);
    // for (int i = 1; i )
    return 0;
}