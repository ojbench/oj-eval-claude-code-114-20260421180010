#include<algorithm>

static inline int* ensure_capacity(int* a, int need) {
    int sz = a ? a[0] : 0;
    int cap = a ? a[1] : 0;
    if (cap >= need) return a;
    int ncap = cap ? cap : 1;
    while (ncap < need) {
        ncap <<= 1;
        if (ncap < 0) { ncap = need; break; }
    }
    int* b = new int[2 + ncap];
    b[0] = sz;
    b[1] = ncap;
    if (sz) std::copy(a + 2, a + 2 + sz, b + 2);
    if (a) delete [] a;
    return b;
}

void Init(int **&p,int n){//初始化,n为vector的个数,传入的p指向nullptr
    p = new int*[n];
    std::fill(p, p + n, nullptr);
}
void Add_element(int **&p,int x,int y){//在第x(1base)个vector后面添加一个元素y
    int idx = x - 1;
    int* a = p[idx];
    int sz = a ? a[0] : 0;
    a = ensure_capacity(a, sz + 1);
    a[2 + sz] = y;
    a[0] = sz + 1;
    p[idx] = a;
}
int Get_element(int **&p,int x,int k){//获取第x(1base)个vector中第k个(1-base)元素的值
    int* a = p[x - 1];
    return a[2 + (k - 1)];
}
void Clear(int **&p,int n){//回收空间
    for (int i = 0; i < n; ++i) {
        if (p[i]) delete [] p[i];
    }
    delete [] p;
    p = nullptr;
}
