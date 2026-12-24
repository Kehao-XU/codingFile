// Lesson9/src/search.cpp
// 三个实验：顺序/折半搜索的比较次数、二叉搜索树的查找与删除、退化成链。
// 对应学案 09 第七节。
// 构建：g++ -O2 -std=c++17 src/search.cpp -o output/search.exe
//
// 练习骨架：TODO 处自己补，参考答案在 solution/search.cpp。

#include <cstdio>
#include <vector>

// ---------------- 顺序搜索 ----------------
// TODO: 有序表上的顺序搜索。从头扫，遇到相等的返回下标；
//       遇到比 x 大的就提前返回 -1（因为后面的只会更大）。
//       cmp 记录每次与 a[i] 的比较次数。
//       自测：n=15、key=10..150 时总比较 120 次，ASL=8.00。
static int seqSearch(const int *a, int n, int x, long long &cmp) {
    // TODO
    for (int i = 0; i < n; ++i) {
        ++cmp;
        if (a[i] == x) {
            return i;
        } else if (a[i] > x) {
            return -1;
        }
    }
    return -1;
}

// ---------------- 折半搜索 ----------------
// TODO: 循环版折半搜索。low=0，high=n-1，每轮取 mid=(low+high)/2，
//       相等返回下标；a[mid]<x 则 low=mid+1，否则 high=mid-1。cmp 记比较次数。
//       自测：n=15 时总比较 49 次，ASL=3.27；查找不存在的 1000 需要 4 次比较。
static int binSearch(const int *a, int n, int x, long long &cmp) {
    // TODO
    cmp = 0;
    int low = 0, high = n - 1, mid;
    while (low <= high) {
        mid = (low + high)/2;
        ++cmp;
        if (a[mid] == x) return mid;
        else if (a[mid] < x) low = mid+1;
        else high = mid - 1;
    }
    return -1;
}

// ---------------- 二叉搜索树 ----------------
struct Node {
    int key;
    Node *left, *right;
    explicit Node(int k) : key(k), left(nullptr), right(nullptr) {}
};

// TODO: 递归插入。比当前结点小往左走，大往右走，走到空就 new 一个结点返回。
//       每次比较非空结点给 cmp 加一。
//       自测：50 30 70 20 40 60 80 依次插入后，树高 3。
static Node *insert(Node *p, int key, long long &cmp) {
    // TODO
    if (!p) return new Node(key);
    ++cmp;
    if (key > p->key) p->left = insert(p->right, key, cmp);
    else if (key < p->key) p->right = insert(p->left, key, cmp);
    return p;
}

// TODO: 查找 key，找到返回 true；cmp 记录比较次数（每访问一个结点比较一次）。
//       自测：查找 40 需要比较 3 次（50→30→40）；查找 35 比较 3 次后失败。
static bool search(Node *p, int key, int &cmp) {
    // TODO
    ++cmp;
    if (!p) return false;
    if (p->key == key) return true;
    else if (key > p->key) return search(p->right, key, cmp);
    else return search(p->left, key, cmp);
}

static void inOrder(Node *p) {
    if (!p) return;
    inOrder(p->left);
    std::printf("%d ", p->key);
    inOrder(p->right);
}

static int height(Node *p) {
    if (!p) return 0;
    int l = height(p->left), r = height(p->right);
    return 1 + (l > r ? l : r);
}

// TODO: 删除关键字 key。三种情况：
//         叶子 / 只有一个孩子 → 用孩子顶替自己；
//         有两个孩子 → 用中序前驱（左子树最右结点）的 key 替换自己，
//                      再到左子树里把那个前驱删掉。
//       删除成功把 ok 置为 true。
//       自测：删掉 30 后中序为 20 40 50 60 70 80。
static Node *erase(Node *p, int key, bool &ok) {
    // TODO
    if (!p) return nullptr;
    if (key > p->key) return erase(p->right, key, ok);
    if (key < p->key) return erase(p->left, key, ok);
    else {
        ok = true;
        if (!p->left || !p->right) {
            
        }
    }
}

static void destroy(Node *p) {
    if (!p) return;
    destroy(p->left);
    destroy(p->right);
    delete p;
}

int main() {
    // ---------- 实验 1：顺序搜索 vs 折半搜索 ----------
    const int n = 15;
    int a[n];
    for (int i = 0; i < n; ++i) a[i] = (i + 1) * 10;

    long long sumSeq = 0, sumBin = 0;
    for (int i = 0; i < n; ++i) {
        long long c1, c2;
        seqSearch(a, n, a[i], c1);
        binSearch(a, n, a[i], c2);
        sumSeq += c1;
        sumBin += c2;
    }
    std::printf("=== 实验 1：顺序搜索 vs 折半搜索（n=%d，查全部元素）===\n", n);
    std::printf("顺序搜索：总比较 %lld 次，ASL = %.2f（理论 (n+1)/2 = %.2f）\n",
                sumSeq, double(sumSeq) / n, (n + 1) / 2.0);
    std::printf("折半搜索：总比较 %lld 次，ASL = %.2f（满二叉树 h=4，理论 %d/%d）\n",
                sumBin, double(sumBin) / n,
                1 * 1 + 2 * 2 + 4 * 3 + 8 * 4, n);

    long long cFailSeq, cFailBin;
    seqSearch(a, n, 1000, cFailSeq);
    binSearch(a, n, 1000, cFailBin);
    std::printf("查一个不存在的数（1000）：顺序 %lld 次比较，折半 %lld 次比较\n",
                cFailSeq, cFailBin);

    // ---------- 实验 2：BST 的建树、查找、删除 ----------
    std::printf("\n=== 实验 2：二叉搜索树 ===\n");
    const int keys[] = {50, 30, 70, 20, 40, 60, 80};
    const int m = sizeof(keys) / sizeof(keys[0]);
    Node *root = nullptr;
    std::printf("插入序列：");
    for (int i = 0; i < m; ++i) {
        long long c = 0;
        root = insert(root, keys[i], c);
        std::printf("%d ", keys[i]);
    }
    std::printf("\n中序：");
    inOrder(root);
    std::printf("\n树高：%d\n", height(root));

    int cmp = 0;
    if (search(root, 40, cmp)) std::printf("查找 40：比较 %d 次，成功\n", cmp);
    if (!search(root, 35, cmp)) std::printf("查找 35：比较 %d 次，失败\n", cmp);

    bool ok = false;
    root = erase(root, 30, ok);
    std::printf("删除 30（有两个孩子，用中序前驱代替）：%s\n", ok ? "成功" : "未找到");
    std::printf("删除后中序：");
    inOrder(root);
    std::printf("\n");
    destroy(root);

    // ---------- 实验 3：有序插入退化成链 ----------
    std::printf("\n=== 实验 3：按升序插入 n 个关键字 ===\n");
    for (int sz : {7, 100, 1000}) {
        Node *t = nullptr;
        for (int i = 1; i <= sz; ++i) {
            long long c = 0;
            t = insert(t, i, c);
        }
        int c = 0;
        search(t, sz, c);
        std::printf("n = %4d：树高 %4d，查找最大值比较 %4d 次\n", sz, height(t), c);
        destroy(t);
    }
    return 0;
}
