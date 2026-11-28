#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

// 打印数组当前状态
void printArray(const vector<int>& arr) {
    cout << "[";
    for (size_t i = 0; i < arr.size(); i++) {
        cout << arr[i];
        if (i + 1 < arr.size()) cout << ", ";
    }
    cout << "]";
}

// 1. 冒泡排序（带每轮状态输出与比较次数统计）
long long bubbleSort(vector<int> arr, bool verbose = false) {
    int n = (int)arr.size();
    long long totalComp = 0;
    for (int i = 0; i < n - 1; i++) {
        int roundComp = 0;
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            roundComp++;
            totalComp++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (verbose) {
            cout << "第 " << (i + 1) << " 轮 | 本轮比较: " << roundComp
                 << " 次 | 累计比较: " << totalComp << " 次 | 数组状态: ";
            printArray(arr);
            cout << endl;
        }
        if (!swapped) break; // 本轮无交换，提前结束
    }
    return totalComp;
}

// 2. 快速排序（选最左元素为枢轴，统计比较次数）
int partition(vector<int>& arr, int low, int high, long long& compCount) {
    int pivot = arr[low];
    int i = low + 1;
    int j = high;
    while (true) {
        while (i <= j) {
            compCount++;
            if (arr[i] <= pivot) i++;
            else break;
        }
        while (i <= j) {
            compCount++;
            if (arr[j] > pivot) j--;
            else break;
        }
        if (i < j) {
            swap(arr[i], arr[j]);
        } else {
            break;
        }
    }
    swap(arr[low], arr[j]);
    return j;
}

void quickSortHelper(vector<int>& arr, int low, int high, long long& compCount) {
    if (low < high) {
        int p = partition(arr, low, high, compCount);
        quickSortHelper(arr, low, p - 1, compCount);
        quickSortHelper(arr, p + 1, high, compCount);
    }
}

long long quickSort(vector<int> arr) {
    long long compCount = 0;
    quickSortHelper(arr, 0, (int)arr.size() - 1, compCount);
    return compCount;
}

// 3. 二分查找（在有序数组中查找目标值，统计比较次数）
int binarySearch(const vector<int>& arr, int target, int& compCount) {
    int left = 0, right = (int)arr.size() - 1;
    compCount = 0;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        compCount++;
        cout << "  第 " << compCount << " 次比较: left=" << left
             << ", right=" << right << ", mid=" << mid
             << ", arr[mid]=" << arr[mid] << endl;
        if (arr[mid] == target) {
            return mid;
        } else if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

int main() {
    // 固定 8 个数字的演示数组
    vector<int> data = {38, 15, 62, 9, 47, 23, 51, 18};

    cout << "=== 1. 冒泡排序逐轮演示（8个数字）===" << endl;
    cout << "初始数组: ";
    printArray(data);
    cout << endl;
    long long bComp8 = bubbleSort(data, true);
    cout << "冒泡排序总比较次数: " << bComp8 << endl << endl;

    cout << "=== 2. 快速排序对比（相同8个数字）===" << endl;
    long long qComp8 = quickSort(data);
    cout << "快速排序总比较次数: " << qComp8 << endl << endl;

    cout << "=== 3. 二分查找演示（有序数组中查找 47）===" << endl;
    vector<int> sortedData = {9, 15, 18, 23, 38, 47, 51, 62};
    int bsComp = 0;
    int idx = binarySearch(sortedData, 47, bsComp);
    cout << "查找结果: 下标 " << idx << "，共比较 " << bsComp << " 次" << endl << endl;

    cout << "=== 4. 不同数据规模下冒泡排序 vs 快速排序比较次数统计 ===" << endl;
    srand(42);
    int sizes[] = {8, 20, 50, 100, 200};
    for (int n : sizes) {
        vector<int> arr(n);
        if (n == 8) {
            arr = data;
        } else {
            for (int i = 0; i < n; i++) arr[i] = rand() % 1000 + 1;
        }
        long long bc = bubbleSort(arr, false);
        long long qc = quickSort(arr);
        cout << "n = " << n << " | 冒泡排序比较次数: " << bc
             << " | 快速排序比较次数: " << qc << endl;
    }
    return 0;
}
