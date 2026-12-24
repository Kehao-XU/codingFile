// Lesson10/src/avl_hash.cpp
// 两个实验：AVL 树的插入与旋转计数；哈希表的线性探查与拉链法对比。
// 对应学案 10 第六节。
// 构建：g++ -O2 -std=c++17 src/avl_hash.cpp -o output/avl_hash.exe

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

// ---------------- AVL 树 ----------------
struct AVLNode {
    int key;
    int height;
    AVLNode *left, *right;
    explicit AVLNode(int k) : key(k), height(1), left(nullptr), right(nullptr) {}
};

static int h(AVLNode *p) { return p ? p->height : 0; }
static void pull(AVLNode *p) {
    int l = h(p->left), r = h(p->right);
    p->height = 1 + (l > r ? l : r);
}
// 平衡因子：课件约定 BF = 右子树高度 - 左子树高度
static int balance(AVLNode *p) { return p ? h(p->right) - h(p->left) : 0; }

// 旋转计数，按类型分开
static int cntLL, cntRR, cntLR, cntRL;

static AVLNode *rotateRight(AVLNode *y) {        // LL 型用
    AVLNode *x = y->left;
    y->left = x->right;
    x->right = y;
    pull(y);
    pull(x);
    return x;
}

static AVLNode *rotateLeft(AVLNode *x) {         // RR 型用
    AVLNode *y = x->right;
    x->right = y->left;
    y->left = x;
    pull(x);
    pull(y);
    return y;
}

// 返回新的子树根；name 记录这一步做了什么（用于打印）
static AVLNode *insert(AVLNode *p, int key, const char **name) {
    if (!p) return new AVLNode(key);

    if (key < p->key) p->left = insert(p->left, key, name);
    else if (key > p->key) p->right = insert(p->right, key, name);
    else return p;                                // 重复关键字不插

    pull(p);
    int bf = balance(p);
    if (bf < -1) {                                // 左子树高 2：LL 或 LR
        if (key < p->left->key) {                 // LL：右旋
            p = rotateRight(p);
            ++cntLL;
            *name = "LL 右旋";
        } else {                                  // LR：先左旋左孩子，再右旋自己
            p->left = rotateLeft(p->left);
            p = rotateRight(p);
            ++cntLR;
            *name = "LR 先左后右";
        }
    } else if (bf > 1) {                          // 右子树高 2：RR 或 RL
        if (key > p->right->key) {                // RR：左旋
            p = rotateLeft(p);
            ++cntRR;
            *name = "RR 左旋";
        } else {                                  // RL：先右旋右孩子，再左旋自己
            p->right = rotateRight(p->right);
            p = rotateLeft(p);
            ++cntRL;
            *name = "RL 先右后左";
        }
    }
    return p;
}

static void inOrder(AVLNode *p) {
    if (!p) return;
    inOrder(p->left);
    std::printf("%d ", p->key);
    inOrder(p->right);
}

static void destroy(AVLNode *p) {
    if (!p) return;
    destroy(p->left);
    destroy(p->right);
    delete p;
}

// ---------------- 哈希：线性探查 ----------------
static int hashFirst(char c) { return c - 'A'; }   // 取首字母在字母表中的位置

static void linearProbing(const std::vector<std::string> &keys, int m) {
    std::vector<std::string> table(m);
    std::vector<int> probes;
    int total = 0;

    for (const std::string &k : keys) {
        int h0 = hashFirst(k[0]) % m;
        int pos = h0, p = 1;
        while (!table[pos].empty()) {
            pos = (pos + 1) % m;
            ++p;
        }
        table[pos] = k;
        probes.push_back(p);
        total += p;
    }

    std::printf("线性探查（m=%d，Hash = 首字母 - 'A'）：\n", m);
    for (int i = 0; i < m; ++i)
        if (!table[i].empty()) std::printf("  [%2d] %s\n", i, table[i].c_str());
    std::printf("  各关键字探查次数：");
    for (int p : probes) std::printf("%d ", p);
    std::printf("\n  成功 ASL = %d/%zu = %.2f\n",
                total, keys.size(), double(total) / keys.size());
}

// ---------------- 哈希：拉链法 ----------------
static void chaining(const std::vector<std::string> &keys, int m) {
    std::vector<std::vector<std::string>> buckets(m);
    std::vector<int> probes;
    int total = 0;

    for (const std::string &k : keys) {
        int b = hashFirst(k[0]) % m;
        buckets[b].push_back(k);
        probes.push_back(static_cast<int>(buckets[b].size()));  // 挂在链表尾部，比较次数=位置
        total += static_cast<int>(buckets[b].size());
    }

    std::printf("\n拉链法（m=%d）：\n", m);
    for (int i = 0; i < m; ++i) {
        if (buckets[i].empty()) continue;
        std::printf("  桶 %2d：", i);
        for (const auto &s : buckets[i]) std::printf("%s ", s.c_str());
        std::printf("\n");
    }
    std::printf("  各关键字探查次数：");
    for (int p : probes) std::printf("%d ", p);
    std::printf("\n  成功 ASL = %d/%zu = %.2f\n",
                total, keys.size(), double(total) / keys.size());
}

int main() {
    // ---------- 实验 1：AVL 插入 ----------
    std::printf("=== 实验 1：AVL 树的插入（课件序列 16 3 7 11 9 26 18 14 15）===\n");
    const int seq[] = {16, 3, 7, 11, 9, 26, 18, 14, 15};
    AVLNode *root = nullptr;
    for (int k : seq) {
        const char *name = "-";
        root = insert(root, k, &name);
        std::printf("插入 %2d：%-12s 树高 %d\n", k, name, h(root));
    }
    std::printf("中序：");
    inOrder(root);
    std::printf("\n总旋转次数：LL=%d RR=%d LR=%d RL=%d，合计 %d\n",
                cntLL, cntRR, cntLR, cntRL, cntLL + cntRR + cntLR + cntRL);
    destroy(root);

    // ---------- 实验 2：哈希 ----------
    std::printf("\n=== 实验 2：哈希表的冲突处理 ===\n");
    const std::vector<std::string> keys = {"Burke", "Ekers", "Broad", "Blum",
                                           "Attlee", "Hecht", "Alton", "Ederly"};
    linearProbing(keys, 26);
    chaining(keys, 26);
    return 0;
}
