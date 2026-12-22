// Lesson13/src/sort.cpp
// 三个实验：八种内部排序的比较/移动次数、快排最坏情况、稳定性。
// 对应学案 13 第六节。
// 构建：g++ -O2 -std=c++17 src/sort.cpp -o output/sort.exe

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
static void insertSort(Elem *a, int n) {
    for (int i = 1; i < n; ++i) {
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
static void bubbleSort(Elem *a, int n) {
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
static void selectSort(Elem *a, int n) {
    for (int i = 0; i < n - 1; ++i) {
        int minIdx = i;
        for (int j = i + 1; j < n; ++j)
            if (less(a[j], a[minIdx])) minIdx = j;
        if (minIdx != i) swapElem(a[i], a[minIdx]);
    }
}

// ---------------- 希尔排序 ----------------
static void shellSort(Elem *a, int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; ++i) {
            Elem t = a[i];
            ++g_mov;
            int j = i - gap;
            while (j >= 0 && less(t, a[j])) {
                a[j + gap] = a[j];
                ++g_mov;
                j -= gap;
            }
            a[j + gap] = t;
            ++g_mov;
        }
    }
}

// ---------------- 归并排序 ----------------
static void mergeSortRec(Elem *a, Elem *tmp, int l, int r) {
    if (l >= r) return;
    int mid = (l + r) / 2;
    mergeSortRec(a, tmp, l, mid);
    mergeSortRec(a, tmp, mid + 1, r);

    int i = l, j = mid + 1, k = l;
    while (i <= mid && j <= r) {
        if (less(a[j], a[i])) tmp[k++] = a[j++];
        else tmp[k++] = a[i++];
        ++g_mov;
    }
    while (i <= mid) { tmp[k++] = a[i++]; ++g_mov; }
    while (j <= r) { tmp[k++] = a[j++]; ++g_mov; }
    for (int t = l; t <= r; ++t) { a[t] = tmp[t]; ++g_mov; }
}

static void mergeSort(Elem *a, int n) {
    std::vector<Elem> tmp(n);
    mergeSortRec(a, tmp.data(), 0, n - 1);
}

// ---------------- 快速排序（取第一个元素为枢轴） ----------------
static void quickSortRec(Elem *a, int low, int high) {
    if (low >= high) return;
    Elem pivot = a[low];
    ++g_mov;
    int i = low, j = high;
    while (i < j) {
        while (i < j && !less(a[j], pivot)) --j;   // 从右找小于枢轴的
        a[i] = a[j];
        ++g_mov;
        while (i < j && !less(pivot, a[i])) ++i;   // 从左找大于枢轴的
        a[j] = a[i];
        ++g_mov;
    }
    a[i] = pivot;
    ++g_mov;
    quickSortRec(a, low, i - 1);
    quickSortRec(a, i + 1, high);
}

static void quickSort(Elem *a, int n) { quickSortRec(a, 0, n - 1); }

// ---------------- 堆排序 ----------------
static void siftDown(Elem *a, int i, int n) {
    Elem t = a[i];
    ++g_mov;
    int j = 2 * i + 1;
    while (j < n) {
        if (j + 1 < n && less(a[j], a[j + 1])) ++j;
        if (!less(t, a[j])) break;
        a[i] = a[j];
        ++g_mov;
        i = j;
        j = 2 * j + 1;
    }
    a[i] = t;
    ++g_mov;
}

static void heapSort(Elem *a, int n) {
    for (int i = (n - 2) / 2; i >= 0; --i) siftDown(a, i, n);
    for (int i = n - 1; i > 0; --i) {
        swapElem(a[0], a[i]);
        siftDown(a, 0, i);
    }
}

// ---------------- 基数排序（LSD，十进制） ----------------
static void radixSort(Elem *a, int n) {
    std::vector<Elem> buf(n);
    int maxKey = 0;
    for (int i = 0; i < n; ++i) maxKey = std::max(maxKey, a[i].key);

    for (int exp = 1; maxKey / exp > 0; exp *= 10) {
        int cnt[10] = {0};
        for (int i = 0; i < n; ++i) ++cnt[(a[i].key / exp) % 10];
        int pos[10];
        pos[0] = 0;
        for (int d = 1; d < 10; ++d) pos[d] = pos[d - 1] + cnt[d - 1];
        for (int i = 0; i < n; ++i) buf[pos[(a[i].key / exp) % 10]++] = a[i];
        for (int i = 0; i < n; ++i) { a[i] = buf[i]; ++g_mov; }
    }
    // 基数排序不比较关键码，g_cmp = 0
}

// ---------------- 辅助 ----------------
static bool sorted(const Elem *a, int n) {
    for (int i = 1; i < n; ++i)
        if (a[i].key < a[i - 1].key) return false;
    return true;
}

// 稳定性：key 相等时 tag 是否保持原顺序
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
