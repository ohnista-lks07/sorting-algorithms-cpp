# 🔢 Sorting Algorithms in C++

> Six sorting algorithms, one random array, and a clock. Which one wins?

![C++](https://img.shields.io/badge/C++-17-00599C?style=flat-square&logo=cplusplus)
![CMake](https://img.shields.io/badge/CMake-3.20+-064F8C?style=flat-square&logo=cmake)

The program creates a random array, gives **the same copy** to every algorithm and measures the time. Then it checks each result with a binary search. All algorithms are written from scratch, without `std::sort`.

## 🏁 The race

Random numbers from -1 000 000 to 1 000 000, time in seconds:

| Algorithm | n = 1 000 | n = 10 000 | n = 100 000 |
|---|---:|---:|---:|
| Bubble | 0.0015 | 0.17 | **23.5** |
| Insertion | 0.00007 | 0.0066 | 0.65 |
| Merge | 0.00008 | 0.0009 | 0.0097 |
| Heap | 0.00003 | 0.0004 | 0.0052 |
| Quick | 0.00004 | 0.0005 | 0.0056 |
| Counting | 0.0015 | 0.0026 | **0.0040** |

*Measured on Linux with `g++ -O2`. Your numbers will be different, but the picture stays the same.*

What the table shows:

- Bubble sort is fine for a small array and hopeless for a big one: 23 seconds against 5 milliseconds.
- When the array grows 10 times, insertion sort becomes about 100 times slower. That is what $O(n^2)$ looks like in practice.
- Counting sort is one of the slowest on 1 000 elements and the fastest on 100 000. Its work depends on the range of values, not only on the size.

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

## ⚠️ A weak spot of quick sort

The pivot here is always the last element. On an already sorted array this is the worst choice, because one part is always empty:

| 50 000 elements | Time |
|---|---:|
| Random | 0.0026 s |
| Already sorted | 0.55 s |

The same algorithm becomes about 200 times slower. A random pivot would make this case very unlikely.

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
└── CMakeLists.txt
```

## 👩‍💻 Author

**Oleksandra Ohnista**, Applied Mathematics student at Ivan Franko National University of Lviv

[GitHub](https://github.com/ohnista-lks07)
