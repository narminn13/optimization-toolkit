
#include <iostream>
#include <vector>
#include <iomanip>
#include "../include/Optimization.h"

int main() {
    std::cout << "\n===== OPTIMIZATION ALGORITHMS TOOLKIT =====\n";

    std::cout << "\n1. Activity Selection\n";

    std::vector<Optimization::Activity> activities = {
        {1, 3}, {2, 5}, {4, 7},
        {1, 8}, {8, 10}, {9, 11}
    };

    auto selected = Optimization::activitySelection(activities);

    std::cout << "Selected activities:\n";

    for (const auto& activity : selected) {
        std::cout << "(" << activity.start
                  << ", " << activity.finish << ")\n";
    }

    std::cout << "\n2. Fractional Knapsack\n";

    std::vector<Optimization::Item> items = {
        {10, 60},
        {20, 100},
        {30, 120}
    };

    double maxValue = Optimization::fractionalKnapsack(50, items);

    std::cout << "Maximum value: " << maxValue << "\n";

    std::cout << "\n3. 0/1 Knapsack\n";

    std::vector<int> weights = {10, 20, 30};
    std::vector<int> values = {60, 100, 120};

    int bestValue = Optimization::zeroOneKnapsack(
        50, weights, values
    );

    std::cout << "Maximum value: " << bestValue << "\n";

    std::cout << "\n4. Minimum Coins\n";

    std::vector<int> coins = {1, 3, 4};
    int amount = 6;

    std::cout << "Minimum coins for " << amount << ": "
              << Optimization::minimumCoins(coins, amount)
              << "\n";

    std::cout << "\n5. Minimum Steps to One\n";

    int number = 10;

    std::cout << "Minimum steps for " << number << ": "
              << Optimization::minimumStepsToOne(number)
              << "\n";

    return 0;
}
