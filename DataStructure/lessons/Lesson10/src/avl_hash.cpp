// Lesson10/src/avl_hash.cpp
// 两个实验：AVL 树的插入与旋转计数；哈希表的线性探查与拉链法对比。
// 对应学案 10 第六节。
// 构建：g++ -O2 -std=c++17 src/avl_hash.cpp -o output/avl_hash.exe
//
// 练习骨架：TODO 处自己补，参考答案在 solution/avl_hash.cpp。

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
static int balance(AVLNode *p) { return p ? h(p->right) - h(p->left) : 0; }

static int cntLL, cntRR, cntLR, cntRL;

// TODO: 右旋（LL 型用）。让 y 的左孩子 x 升起来当新根：
//       y->left = x->right; x->right = y; 然后先 pull(y) 再 pull(x)。
// TODO: 左旋（RR 型用），与右旋对称。
static AVLNode *rotateRight(AVLNode *y) {
    // TODO
    AVLNode *x = y->left;
    y->left = x->right;
    x->right = y;
    pull(y);
    pull(x);
    return x;
}

static AVLNode *rotateLeft(AVLNode *x) {
    // TODO
    AVLNode *y = x->right;
    x->right = y->left;
    y->left = x;
    pull(x);
    pull(y);
    return y;
}

// TODO: AVL 插入。先按 BST 递归插进去，回来 pull 更新高度，
//       再检查平衡因子（课件约定：BF = 右高 - 左高）：
//         < -1：左子树高，插在左孩子的左边是 LL（右旋），否则是 LR（先左旋孩子再右旋自己）
//         >  1：右子树高，插在右孩子的右边是 RR（左旋），否则是 RL（先右旋孩子再左旋自己）
//       每做一种旋转给对应的计数器加一，并把 *name 写成如 "LL 右旋" 这样的描述。
//       自测：按 16 3 7 11 9 26 18 14 15 插入，共发生 5 次旋转（LR 两次，其余各一次），
//             最终树高 4。
static AVLNode *insert(AVLNode *p, int key, const char **name) {
    // TODO
    if (!p) return new AVLNode(key);
    if (key > p->key) {
        p->right = insert(p->right, key, name);
    } else if (key < p->key) {
        p->left = insert(p->left, key, name);
    } else return p;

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

// TODO: 线性探查建表并统计。对每个 key：
//         从 h0 = hashFirst(k[0]) % m 开始，若该位置被占就 (pos+1)%m 往后找；
//         probes 记录每个 key 的探查次数，最后打印表格和成功 ASL = total / keys.size()。
//       自测：8 个名字、m=26 时成功 ASL = 18/8 = 2.25。
static void linearProbing(const std::vector<std::string> &keys, int m) {
    // TODO
    std::vector<std::string> table(m);
    std::vector<int> probes;
    int total = 0;

    for (const std::string key : keys) {
        int h = hashFirst(key[0]) % m;
        int pos = h;
        int p = 1;

        while (!table[pos].empty()) {
            ++p;
            pos = (pos + 1) % m;
        }
        table[pos] = key;
        probes.push_back(p);
        total += p;
    }
}

// TODO: 拉链法。每个桶是一条链，新元素挂到链尾；探查次数 = 它在链上的位置（从 1 开始）。
//       自测：同样 8 个名字、m=26 时成功 ASL = 13/8 ≈ 1.62。
static void chaining(const std::vector<std::string> &keys, int m) {
    // TODO
    struct key_node{
        std::string key;
        key_node* next;
        key_node(const std::string k):key(k), next(nullptr){}
    };
    std::vector<key_node *> table(m,nullptr);
    std::vector<int> probes;
    int total = 0;

    for (const std::string& key : keys) {
        int pos = hashFirst(key[0]) % m;
        int p = 1;
        if (table[pos] == nullptr) {
            table[pos] = new key_node(key);
        } else {
            key_node* last_node = table[pos];
            while (last_node->next != nullptr) {
                last_node = last_node->next;
                ++p;
            }
            ++p;
            last_node->next = new key_node(key);
        }
        probes.push_back(p);
        total += p;
    }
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
