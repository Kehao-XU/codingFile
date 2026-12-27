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
    for (int i = 0; i < n; ++i) {
        Elem t = a[i];
        ++g_mov;
        int j = i - 1;
        while (j >= 0 && less(t, a[j])) {
            a[j + 1] = a[j];
            ++g_mov;
            --j;
        }
        a[j + 1] = t;
        ++g_mov;
    }
}

// ---------------- 冒泡排序（带提前结束） ----------------
// TODO: 每趟从前往后比较相邻元素，逆序就交换；
//       某一趟没有发生交换就提前结束。
//       自测：n=10 时比较 45 次、移动 81 次。
static void bubbleSort(Elem *a, int n) {
    // TODO
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; ++j) {
            if (less(a[j + 1], a[j])) {
                swapElem(a[j], a[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

// ---------------- 直接选择排序 ----------------
// TODO: 第 i 趟在 a[i..n-1] 里选最小的，和 a[i] 交换。
//       自测：比较 45 次、移动 24 次；不稳定。
static void selectSort(Elem *a, int n) {
    // TODO
    for (int i = 0; i < n - 1; ++i) {
        int min_id = i;
        for (int j = i + 1; j < n; ++j) {
            if (less(a[j], a[min_id])) {
                min_id = j;
            }
        }
        if(min_id != i) swapElem(a[i], a[min_id]);
    }
}

// ---------------- 希尔排序 ----------------
// TODO: gap 从 n/2 开始每次减半，对每个 gap 做「间隔为 gap 的插入排序」。
//       自测：n=10 时比较 29 次、移动 57 次。
static void shellSort(Elem *a, int n) {
    // TODO
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; ++i) {
            Elem t = a[i];
            int j = i - gap;
            while (j >= 0 && less(t, a[j])) {
                a[j + gap] = a[j];
                j -= gap;
            }
            a[j + gap] = t;
        }
    }
}

static void mergeSortRec(Elem *a, Elem *tmp, int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    //下面两个函数调用把这个序列的左半部分和右半部分排好序
    mergeSortRec(a, tmp, l, mid);
    mergeSortRec(a, tmp, mid, r);

    int i = l, j = mid + 1, k = l; //k是tmp的迭代器
    while (i <= mid && j <= r) {
        //在排好序的状态下，不断比较左半部分和右半部分的元素，让较小的放入tmp数组
        //本质就是合并两个升序数列
        if (less(a[j], a[i])) tmp[k++] = a[j++];
        else tmp[k++] = a[i++];
    }
    //在半个序列已经全部进tmp的情况下，另外半个序列总是会有一些剩余
    //这些剩余本来就是升序的，可以直接逐个放进tmp数组
    while (i <= mid) tmp[k++] = a[i++];
    while (j <= r) tmp[k++] = a[j++];
    //将tmp数组逐个放进原数组
    for (int t = l; t <= r; ++t) a[t] = tmp[t];
}

// ---------------- 归并排序 ----------------
// TODO: 递归二分，合并时用临时数组，比较两个子序列当前元素取小的。
//       自测：比较 22 次、移动 68 次；稳定。
static void mergeSort(Elem *a, int n) {
    // TODO
    Elem* tmp;
    mergeSortRec(a, tmp, 0, n - 1);
}

static void recQuickSort(Elem *a, int low, int high) {
    if (low >= high) return;

    Elem pivot = a[low];//先暂存一下枢轴
    int i = low, j = high;//两个指针分别指向区间的左右端点
    while (i < j) {//i始终在j左边，相遇的地方就是枢轴应该放的位置
        //从右边找小于枢轴的，放到枢轴左边（i处）
        while (i < j && less(pivot, a[j])) --j;
        a[i] = a[j];
        //从左边找大于枢轴的，放到枢轴右边（j处）
        while (i < j && less(a[i], pivot)) ++i;
        a[j] = a[i];
    }
    a[i] = pivot;
    //在对枢轴左边和枢轴右边调用快排之前，上面的代码段保证了左边的元素都小于右边的元素
    //而最终这个递归函数达到的效果是左右两边都是有序的，那总体必然有序

    recQuickSort(a, low, i - 1);
    recQuickSort(a, i + 1, high);
}

// ---------------- 快速排序 ----------------
// TODO: 取第一个元素为枢轴，挖坑填数式划分：先从右找小于枢轴的填到左边坑，
//       再从左找大于枢轴的填到右边坑，直到 i==j，把枢轴放到 i，再递归两边。
//       自测：n=10 时比较 33 次、移动 36 次；有序输入会退化成 O(n^2)。
static void quickSort(Elem *a, int n) {
    // TODO
    recQuickSort(a, 0, n - 1);
}

// ---------------- 堆排序 ----------------

//对a[i]进行下沉
static void siftDown(Elem* a, int i, int n) {
    Elem t = a[i];
    int j = 2 * n + 1;
    while (j < n) {
        if (j + 1 < n && less(a[j], a[j + 1])) ++j;
        if (less(a[j], t)) break;
        a[i] = a[j];
        i = j;
        j = j * 2 + 1;
    }
    a[i] = t;
}

// TODO: 先建最大堆（从最后一个非叶结点起 siftDown），
//       再反复把堆顶和末尾交换、对前面 n-1 个元素 siftDown。
//       自测：n=10 时比较 41 次、移动 71 次；不稳定。
static void heapSort(Elem *a, int n) {
    // TODO
    for (int i = (n - 2) / 2; i >= 0; --i) siftDown(a, i, n);
    for (int i = n - 1; i > 0; --i) {
        swapElem(a[0], a[i]);
        siftDown(a, 0, i);
    }
}

// ---------------- 基数排序（LSD，十进制） ----------------
// TODO: 按个位、十位……做稳定分配收集（计数排序），不比较关键码，所以 g_cmp 始终为 0。
//       自测：n=10 时 g_cmp = 0，移动 20 次；稳定。
static void radixSort(Elem *a, int n) {
    // TODO
    std::vector<Elem> buf(n);
    int maxKey = 0;
    for (int i = 0; i < n; ++i) {
        maxKey = std::max(maxKey, a[i].key);
    }

    for (int exp = 1; maxKey / exp > 0; exp *= 10) {
        int cnt[10] = {};
        //统计在这个位上是0，1，……，9的数共有几个
        for (int i = 0; i < n; ++i) ++cnt[(a[i].key / exp) % 10];
        int pos[10];
        pos[0] = 0;        //每个位对应的输入从对应的pos开始
        for (int d = 1; d < 10; ++d) pos[d] = pos[d - 1] + cnt[d - 1];
        for (int i = 0; i < n; ++i) buf[pos[(a[i].key / exp) % 10]++] = a[i];
        for (int i = 0; i < n; ++i) a[i] = buf[i];
    }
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
