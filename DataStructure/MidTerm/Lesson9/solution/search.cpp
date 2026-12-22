// Lesson9/src/search.cpp
// 三个实验：顺序/折半搜索的比较次数、二叉搜索树的查找与删除、退化成链。
// 对应学案 09 第七节。
// 构建：g++ -O2 -std=c++17 src/search.cpp -o output/search.exe

#include <cstdio>
#include <vector>

// ---------------- 顺序搜索 ----------------
static int seqSearch(const int *a, int n, int x, long long &cmp) {
    cmp = 0;
    for (int i = 0; i < n; ++i) {
        ++cmp;
        if (a[i] == x) return i;
        if (a[i] > x) return -1;   // 有序表：一旦大于 x 就可以停
    }
    return -1;
}

// ---------------- 折半搜索 ----------------
static int binSearch(const int *a, int n, int x, long long &cmp) {
    int low = 0, high = n - 1;
    cmp = 0;
    while (low <= high) {
        int mid = (low + high) / 2;
        ++cmp;
        if (a[mid] == x) return mid;
        if (a[mid] < x) low = mid + 1;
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

// 插入：返回子树根。每个结点只向下走一次，比较次数由 cmp 累加
static Node *insert(Node *p, int key, long long &cmp) {
    if (!p) return new Node(key);
    ++cmp;
    if (key < p->key) p->left = insert(p->left, key, cmp);
    else if (key > p->key) p->right = insert(p->right, key, cmp);
    return p;
}

static bool search(Node *p, int key, int &cmp) {
    cmp = 0;
    while (p) {
        ++cmp;
        if (key == p->key) return true;
        p = key < p->key ? p->left : p->right;
    }
    return false;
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

// 删除：找到要删的结点，分三种情况处理
static Node *erase(Node *p, int key, bool &ok) {
    if (!p) return nullptr;
    if (key < p->key) {
        p->left = erase(p->left, key, ok);
    } else if (key > p->key) {
        p->right = erase(p->right, key, ok);
    } else {
        ok = true;
        if (!p->left || !p->right) {           // 叶子或只有一棵子树
            Node *child = p->left ? p->left : p->right;
            delete p;
            return child;
        }
        // 有两棵子树：用中序前驱（左子树最右）替换
        Node *q = p->left;
        while (q->right) q = q->right;
        p->key = q->key;
        p->left = erase(p->left, q->key, ok);
    }
    return p;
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

    // 失败查找：比所有数都大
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
