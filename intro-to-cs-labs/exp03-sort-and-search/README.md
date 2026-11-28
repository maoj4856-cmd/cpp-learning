# 实验三：算法与数据结构可视化体验（C++ 实现）

本目录包含《计算机导论》实验三的 C++ 实现代码 [`sort_and_search.cpp`](./sort_and_search.cpp)，主要实现了：

1. **冒泡排序（Bubble Sort）**：逐轮输出数组状态、统计比较次数，包含“本轮无交换提前结束”优化；
2. **快速排序（Quick Sort）**：基于枢轴分区与递归分治，统计总比较次数；
3. **二分查找（Binary Search）**：在有序数组中折半查找目标值并输出每次比较的区间与中点；
4. **不同规模对比测试**：自动统计 `n = 8, 20, 50, 100, 200` 时冒泡排序与快速排序的比较次数。

## 编译与运行
```bash
g++ -O2 -std=c++17 sort_and_search.cpp -o sort_and_search
./sort_and_search
```
