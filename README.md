
# Optimization Algorithms Toolkit

A C++17 project implementing classical Greedy and Dynamic Programming algorithms.

## Algorithms

### Greedy Algorithms
- Activity Selection
- Fractional Knapsack

### Dynamic Programming
- 0/1 Knapsack
- Minimum Coin Change
- Minimum Steps to One

## Time Complexity

| Algorithm | Time Complexity | Space Complexity |
|---|---|---|
| Activity Selection | O(n log n) | O(n) |
| Fractional Knapsack | O(n log n) | O(n) |
| 0/1 Knapsack | O(n × W) | O(n × W) |
| Minimum Coins | O(amount × n) | O(amount) |
| Minimum Steps to One | O(n) | O(n) |

## Compile and Run

Main application:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp -o optimization
./optimization
```

Tests:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude tests/test_optimization.cpp -o optimization_tests
./optimization_tests
```

## Concepts Demonstrated

- Greedy strategy
- Dynamic Programming
- Optimal substructure
- Overlapping subproblems
- Time and space complexity
- Algorithm design and analysis
