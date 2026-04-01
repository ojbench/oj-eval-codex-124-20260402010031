#include <bits/stdc++.h>
using namespace std;

struct FastIO {
    static const int S = 1 << 20;
    int idx, size;
    char ibuf[S];
    char obuf[S];
    int oidx;
    FastIO(): idx(0), size(0), oidx(0) {}
    inline char gc() {
        if (idx >= size) {
            size = fread(ibuf, 1, S, stdin);
            idx = 0;
            if (size == 0) return EOF;
        }
        return ibuf[idx++];
    }
    template<typename T>
    bool readInt(T &out) {
        out = 0;
        int sign = 1;
        char c = gc();
        if (c == EOF) return false;
        while (c != '-' && (c < '0' || c > '9')) {
            c = gc();
            if (c == EOF) return false;
        }
        if (c == '-') { sign = -1; c = gc(); }
        for (; c >= '0' && c <= '9'; c = gc()) out = out * 10 + (c - '0');
        out *= sign;
        return true;
    }
    inline void pc(char c) {
        if (oidx >= S) { fwrite(obuf, 1, oidx, stdout); oidx = 0; }
        obuf[oidx++] = c;
    }
    inline void putsTN(bool ok) {
        if (oidx + 2 >= S) { fwrite(obuf, 1, oidx, stdout); oidx = 0; }
        obuf[oidx++] = ok ? 'T' : 'N';
        obuf[oidx++] = '\n';
    }
    void flush() { if (oidx) fwrite(obuf, 1, oidx, stdout), oidx = 0; }
} io;

struct SegTree {
    int n;
    vector<int> mx;
    vector<int> lz;
    SegTree(int n_=0): n(n_) { if (n>0){ mx.assign(4*n+5, 0); lz.assign(4*n+5, 0);} }
    inline void apply(int p, int v){ mx[p] += v; lz[p] += v; }
    inline void push(int p){ if (lz[p]){ int v=lz[p]; apply(p<<1, v); apply(p<<1|1, v); lz[p]=0; } }
    inline void pull(int p){ mx[p] = max(mx[p<<1], mx[p<<1|1]); }
    void range_add(int p, int l, int r, int ql, int qr, int v){
        if (ql<=l && r<=qr){ apply(p, v); return; }
        push(p);
        int m=(l+r)>>1;
        if (ql<=m) range_add(p<<1, l, m, ql, qr, v);
        if (qr>m)  range_add(p<<1|1, m+1, r, ql, qr, v);
        pull(p);
    }
    int range_max(int p, int l, int r, int ql, int qr){
        if (ql<=l && r<=qr) return mx[p];
        push(p);
        int m=(l+r)>>1; int res = INT_MIN;
        if (ql<=m) res = max(res, range_max(p<<1, l, m, ql, qr));
        if (qr>m)  res = max(res, range_max(p<<1|1, m+1, r, ql, qr));
        return res;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // Use FastIO directly to avoid iostream overhead
    int x, k, p;
    if (!io.readInt(x)) return 0;
    io.readInt(k);
    io.readInt(p);
    int segments = max(0, x-1);
    SegTree st(segments);
    for (int i=0;i<p;i++){
        int u,v,n; io.readInt(u); io.readInt(v); io.readInt(n);
        if (u>=v || segments==0){ io.putsTN(true); continue; }
        int l=u, r=v-1;
        if (l<1) l=1; if (r>segments) r=segments; // clamp just in case
        int m = st.range_max(1,1,segments,l,r);
        if (m + n <= k){
            st.range_add(1,1,segments,l,r,n);
            io.putsTN(true);
        } else {
            io.putsTN(false);
        }
    }
    io.flush();
    return 0;
}
