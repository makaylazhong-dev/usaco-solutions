// USACO 2025 US Open, Gold Problem 2: Election Queries
// Language: C++

#include <bits/stdc++.h>

using namespace std;

const int N = 2e5 + 10;
const int B = 333;

int n, m;
int a[N], cnt[N];
// vector
int q[N], tot;
// int maxx[N], minn[N];
set<int> s[N];
int smax[N], smin[N];
// int maxx;
multiset<int> S;

void add(int x) {
    
    S.erase(S.find(cnt[x]));
    ++cnt[x];
    S.insert(cnt[x]);
    // cout << 1 << '\n';
    if (cnt[x] - 1 < B) {
        s[cnt[x] - 1].erase(x);
    }
    if (cnt[x] - 1 >= B) {
        int k = 0;
        for (int j = 1; j <= tot; ++j) {
            if (q[j] == x) {
                k = j;
            }
        }
        for (int j = k; j < tot; ++j) {
            swap(q[j], q[j + 1]);
        }
        q[tot] = 0;
        --tot;
    }
    if (cnt[x] < B) {
        s[cnt[x]].insert(x);
    }
    if (cnt[x] >= B) {
        q[++tot] = x;
        for (int j = tot; j >= 1; --j) {
            if (cnt[q[j]] < cnt[q[j - 1]]) {
                swap(q[j], q[j - 1]);
            }
        }
    }
    
}

void del(int x) {
    S.erase(S.find(cnt[x]));
    --cnt[x];
    S.insert(cnt[x]);
    
    if (cnt[x] + 1 < B) {
        s[cnt[x] + 1].erase(x);
    }
    if (cnt[x] + 1 >= B) {
        int k = 0;
        for (int j = 1; j <= tot; ++j) {
            if (q[j] == x) {
                k = j;
            }
        }
        for (int j = k; j < tot; ++j) {
            swap(q[j], q[j + 1]);
        }
        q[tot] = 0;
        --tot;
    }
    if (cnt[x] < B) {
        s[cnt[x]].insert(x);
    }
    if (cnt[x] >= B) {
        q[++tot] = x;
        for (int j = tot; j >= 1; --j) {
            if (cnt[q[j]] < cnt[q[j - 1]]) {
                swap(q[j], q[j - 1]);
            }
        }
    }
}

int query() {
    int res = 0;
    smax[B] = -1000000000;
    smin[B] = 1000000000;
    for (int i = B - 1; i; --i) {
        smax[i] = smax[i + 1];
        smin[i] = smin[i + 1];
        if (!s[i].empty()) smax[i] = max(smax[i], *s[i].rbegin());
        if (!s[i].empty()) smin[i] = min(smin[i], *s[i].begin());
    }
    int maxx = *S.rbegin();
    for (int i = B - 1; i; --i) {
        res = max(res, smax[i] - smin[max(1, maxx - i)]);
        res = max(res, smax[max(1, maxx - i)] - smin[i]);
    }
    
    for (int i = 1; i <= tot; ++i) {
        int x = cnt[q[i]];
        res = max(res, q[i] - smin[max(1, maxx - x)]);
        res = max(res, smax[max(1, maxx - x)] - q[i]);
    }
    int j = tot;
    int Max = -1000000000;
    int Min = 1000000000;
    for (int i = 1; i <= tot; ++i) {
        while (j && cnt[q[j]] + cnt[q[i]] >= maxx) {
            
            Max = max(Max, q[j]);
            Min = min(Min, q[j]);
            --j;
        }
        res = max(res, Max - q[i]);
        res = max(res, q[i] - Min);
    }
    return res;
}

int main() {
    scanf("%d%d", &n, &m);
    for (int i = 0; i <= n; ++i) {
        smax[i] = -1000000000;
        smin[i] = 1000000000;
    }
    for (int i = 1; i <= n; ++i) {
        S.insert(0);
        s[0].insert(i);
    }
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &a[i]);
        add(a[i]);
    }
    for (int i = 1; i <= m; ++i) {
        int x, y;
        scanf("%d%d", &x, &y);
        del(a[x]);
        
        a[x] = y;
        add(a[x]);
        printf("%d\n", query());
    }
    return 0;
}