# 🔢 Sorting Algorithms in C++

> Six sorting algorithms, one random array, and a clock. Which one wins?

![C++](https://img.shields.io/badge/C++-17-00599C?style=flat-square&logo=cplusplus)
![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?style=flat-square&logo=cmake)

The program creates a random array, gives **the same copy** to every algorithm and measures the time. Then it checks each result with a binary search. All algorithms are written from scratch, without `std::sort`.

## 🏁 The race

![Sorting time by array size](benchmarks/chart.png)

Both axes are logarithmic: each step up means 10 times more time. Otherwise bubble sort would squash all the other lines to zero.

Time in seconds:

| n | Bubble | Insertion | Quick | Merge | Heap | Counting |
|---:|---:|---:|---:|---:|---:|---:|
| 10 | 0.000002 | 0.000001 | 0.000002 | 0.000003 | 0.000002 | 0.000010 |
| 100 | 0.000050 | 0.000020 | 0.000010 | 0.000020 | 0.000020 | 0.000012 |
| 1 000 | 0.004 | 0.001 | 0.0001 | 0.0002 | 0.0002 | 0.000016 |
| 10 000 | 0.17 | 0.03 | 0.0007 | 0.0012 | 0.0013 | 0.00006 |
| 100 000 | **19.06** | 3.8 | 0.07 | 0.012 | 0.013 | **0.0005** |

The raw data is in [`benchmarks/times.csv`](benchmarks/times.csv).

What the numbers show:

- **On 10 elements the simple algorithms are fine.** Insertion sort is the fastest and counting sort is the slowest.
- **On 100 000 elements the order is upside down.** Bubble sort needs 19 seconds, counting sort needs half a millisecond.
- **$O(n^2)$ is easy to see.** When the array grows from 10 000 to 100 000, bubble and insertion sort become more than 100 times slower, while merge and heap sort become only 10 times slower.
- **Quick sort slows down at the end.** It wins against merge and heap sort up to 10 000 elements and loses on 100 000. A likely reason is repeated values, see below.

## 📊 Complexity

| Algorithm | Best | Average | Worst | Extra memory | Stable |
|---|---|---|---|---|:---:|
| Bubble | $O(n^2)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ | ✅ |
| Insertion | $O(n)$ | $O(n^2)$ | $O(n^2)$ | $O(1)$ | ✅ |
| Merge | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(n)$ | ✅ |
| Heap | $O(n \log n)$ | $O(n \log n)$ | $O(n \log n)$ | $O(\log n)$ | ❌ |
| Quick | $O(n \log n)$ | $O(n \log n)$ | $O(n^2)$ | $O(\log n)$ to $O(n)$ | ❌ |
| Counting | $O(n + k)$ | $O(n + k)$ | $O(n + k)$ | $O(n + k)$ | n/a |

$k$ is the range of values, `max - min + 1`. The values describe this implementation: bubble sort has no early exit, and heap and quick sort use recursion, which takes stack memory. Counting sort here rebuilds plain numbers, so stability does not apply.

## ⚙️ How they work

**Bubble sort** compares neighbours and swaps them. After each pass the biggest element is at the end.

**Insertion sort** takes the next element and moves it left until it finds its place, like sorting cards in your hand.

**Merge sort** splits the array in half, sorts both halves and merges them:

```mermaid
flowchart TD
    A["5 2 4 1"] --> B["5 2"]
    A --> C["4 1"]
    B --> D["2 5"]
    C --> E["1 4"]
    D --> F["1 2 4 5"]
    E --> F
```

**Heap sort** builds a tree where every parent is bigger than its children. The root is the maximum, so it goes to the end, and the heap is repaired. For the element with index $i$ the children are at $2i + 1$ and $2i + 2$.

**Quick sort** takes the last element as a pivot and moves everything smaller to the left of it, then repeats for both parts.

**Counting sort** does not compare elements at all. It counts how many times each value appears and writes them back in order. The index is shifted by `min`, so negative numbers work too.

## ⚠️ Weak spots of quick sort

The pivot here is always the last element, and this causes two problems.

**An already sorted array.** One part is always empty, so the array is not really divided. On 50 000 elements:

| Array | Time |
|---|---:|
| Random | 0.0026 s |
| Already sorted | 0.55 s |

**Many repeated values.** Elements equal to the pivot all go to the same side. On 100 000 random elements:

| Values from | Time |
|---|---:|
| -1 000 000 to 1 000 000 | 0.012 s |
| -1 000 to 1 000 | 0.019 s |
| -100 to 100 | 0.10 s |
| -10 to 10 | 0.89 s |

A random pivot helps with the first problem, and splitting into three parts (smaller, equal, bigger) helps with the second.

*These two tables were measured separately on Linux: the first with `-O2`, the second without optimization.*

## 🔍 Binary search

It works only on a sorted array. Each step throws away half of the elements, so the complexity is $O(\log n)$: for 100 000 elements it needs at most 17 steps.

## 🚀 Run it

```bash
git clone https://github.com/ohnista-lks07/sorting-algorithms-cpp.git
cd sorting-algorithms-cpp
cmake -B build
cmake --build build
./build/sorting
```

Enter the size of the array and the range. For the range `20` the numbers are from -20 to 20.

```
Size array : 5
Range : 20

Number for binary search :15
Array : 1 -1 -3 5 15

Bubble : -3 -1 1 5 15
Index of 15 : 4
Time: 1e-06 seconds
```

For big arrays only the first 10 elements are printed.

## ✅ Tests

```bash
./build/tests
```

Every algorithm is checked on one element, a sorted array, a reversed array, repeated values and negative numbers.

## 📁 Files

```
├── sorting.h        declarations
├── sorting.cpp      algorithms and binary search
├── main.cpp         random array and time measurement
├── tests.cpp        tests
├── benchmarks/      chart and raw measurements
└── CMakeLists.txt
```

## 👩‍💻 Author

**Oleksandra Ohnista**, Applied Mathematics student at Ivan Franko National University of Lviv

[GitHub](https://github.com/ohnista-lks07)
