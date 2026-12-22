// Lesson13/src/sort.cpp
// 三个实验：八种内部排序的比较/移动次数、快排最坏情况、稳定性。
// 对应学案 13 第六节。
// 构建：g++ -O2 -std=c++17 src/sort.cpp -o output/sort.exe
//
// 练习骨架：TODO 处自己补，参考答案在 solution/sort.cpp。

#include <algorithm>
#include <cstdio>
#include <vector>

struct Elem {
    int key;
    int tag;   // 原始下标，用来检查稳定性
};

static long long g_cmp, g_mov;   // 比较次数、移动次数（一次赋值算一次移动）

static bool less(const Elem &a, const Elem &b) {
    ++g_cmp;
    return a.key < b.key;
}

static void swapElem(Elem &a, Elem &b) {
    Elem t = a;
    a = b;
    b = t;
    g_mov += 3;
}

// ---------------- 直接插入排序 ----------------
// TODO: 从第 2 个元素开始，把 a[i] 插到前面已排好的序列里。
//       用 t 暂存 a[i]，边比较边后移，最后放进空位。每次赋值给 g_mov 加一。
//       自测：n=10 的数据上比较 33 次、移动 45 次。
static void insertSort(Elem *a, int n) {
    // TODO
}

// ---------------- 冒泡排序（带提前结束） ----------------
// TODO: 每趟从前往后比较相邻元素，逆序就交换；
//       某一趟没有发生交换就提前结束。
//       自测：n=10 时比较 45 次、移动 81 次。
static void bubbleSort(Elem *a, int n) {
    // TODO
}

// ---------------- 直接选择排序 ----------------
// TODO: 第 i 趟在 a[i..n-1] 里选最小的，和 a[i] 交换。
//       自测：比较 45 次、移动 24 次；不稳定。
static void selectSort(Elem *a, int n) {
    // TODO
}

// ---------------- 希尔排序 ----------------
// TODO: gap 从 n/2 开始每次减半，对每个 gap 做「间隔为 gap 的插入排序」。
//       自测：n=10 时比较 29 次、移动 57 次。
static void shellSort(Elem *a, int n) {
    // TODO
}

// ---------------- 归并排序 ----------------
// TODO: 递归二分，合并时用临时数组，比较两个子序列当前元素取小的。
//       自测：比较 22 次、移动 68 次；稳定。
static void mergeSort(Elem *a, int n) {
    // TODO
}

// ---------------- 快速排序 ----------------
// TODO: 取第一个元素为枢轴，挖坑填数式划分：先从右找小于枢轴的填到左边坑，
//       再从左找大于枢轴的填到右边坑，直到 i==j，把枢轴放到 i，再递归两边。
//       自测：n=10 时比较 33 次、移动 36 次；有序输入会退化成 O(n^2)。
static void quickSort(Elem *a, int n) {
    // TODO
}

// ---------------- 堆排序 ----------------
// TODO: 先建最大堆（从最后一个非叶结点起 siftDown），
//       再反复把堆顶和末尾交换、对前面 n-1 个元素 siftDown。
//       自测：n=10 时比较 41 次、移动 71 次；不稳定。
static void heapSort(Elem *a, int n) {
    // TODO
}

// ---------------- 基数排序（LSD，十进制） ----------------
// TODO: 按个位、十位……做稳定分配收集（计数排序），不比较关键码，所以 g_cmp 始终为 0。
//       自测：n=10 时 g_cmp = 0，移动 20 次；稳定。
static void radixSort(Elem *a, int n) {
    // TODO
}

// ---------------- 辅助 ----------------
static bool sorted(const Elem *a, int n) {
    for (int i = 1; i < n; ++i)
        if (a[i].key < a[i - 1].key) return false;
    return true;
}

static bool stable(const Elem *a, int n) {
    for (int i = 1; i < n; ++i)
        if (a[i].key == a[i - 1].key && a[i].tag < a[i - 1].tag) return false;
    return true;
}

static void print(const char *name, const Elem *a, int n) {
    std::printf("%-8s 比较 %4lld  移动 %4lld  %s  稳定性：%s\n",
                name, g_cmp, g_mov, sorted(a, n) ? "排序正确" : "排序错误",
                stable(a, n) ? "稳定" : "不稳定");
}

typedef void (*SortFn)(Elem *, int);

int main() {
    // ---------- 实验 1：八种排序 ----------
    const int base[] = {49, 38, 65, 97, 76, 13, 27, 49, 55, 4};
    const int n = sizeof(base) / sizeof(base[0]);
    Elem orig[10];
    for (int i = 0; i < n; ++i) orig[i] = {base[i], i};

    std::printf("=== 实验 1：八种排序（n=%d，含两个 49）===\n", n);
    std::printf("原始数据：");
    for (int i = 0; i < n; ++i) std::printf("%d ", base[i]);
    std::printf("\n");

    struct { const char *name; SortFn fn; } algos[] = {
        {"插入", insertSort}, {"冒泡", bubbleSort}, {"选择", selectSort},
        {"希尔", shellSort}, {"归并", mergeSort}, {"快排", quickSort},
        {"堆排序", heapSort}, {"基数", radixSort},
    };
    for (auto &al : algos) {
        Elem a[10];
        for (int i = 0; i < n; ++i) a[i] = orig[i];
        g_cmp = g_mov = 0;
        al.fn(a, n);
        print(al.name, a, n);
    }

    // ---------- 实验 2：快排最坏情况（已有序） ----------
    std::printf("\n=== 实验 2：快速排序在已升序数组上的表现（取第一个为枢轴）===\n");
    for (int sz : {10, 100, 1000}) {
        std::vector<Elem> a(sz);
        for (int i = 0; i < sz; ++i) a[i] = {i + 1, i};
        g_cmp = g_mov = 0;
        quickSort(a.data(), sz);
        std::printf("n = %4d：比较 %7lld 次（n(n-1)/2 = %7d）\n",
                    sz, g_cmp, sz * (sz - 1) / 2);
    }

    // ---------- 实验 3：稳定性再测 ----------
    std::printf("\n=== 实验 3：稳定性再测（输入 2a 2b 1c）===\n");
    Elem s3[3] = {{2, 0}, {2, 1}, {1, 2}};
    for (auto &al : algos) {
        Elem a[3];
        for (int i = 0; i < 3; ++i) a[i] = s3[i];
        g_cmp = g_mov = 0;
        al.fn(a, 3);
        std::printf("%-8s %s\n", al.name, stable(a, 3) ? "稳定" : "不稳定");
    }
    return 0;
}
