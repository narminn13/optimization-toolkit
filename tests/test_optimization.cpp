
#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>
#include "../include/Optimization.h"

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& name) {
    if (condition) {
        std::cout << "[PASS] " << name << "\n";
        ++passed;
    } else {
        std::cout << "[FAIL] " << name << "\n";
        ++failed;
    }
}

int main() {
    using Activity = Optimization::Activity;
    using Item = Optimization::Item;

    std::vector<Activity> activities = {
        {1, 3}, {2, 5}, {4, 7}, {1, 8}, {8, 10}
    };

    auto selected = Optimization::activitySelection(activities);

    check(
        selected.size() == 3,
        "Activity Selection"
    );

    std::vector<Item> items = {
        {10, 60}, {20, 100}, {30, 120}
    };

    double fractionalResult =
        Optimization::fractionalKnapsack(50, items);

    check(
        std::abs(fractionalResult - 240.0) < 0.0001,
        "Fractional Knapsack"
    );

    std::vector<int> weights = {10, 20, 30};
    std::vector<int> values = {60, 100, 120};

    check(
        Optimization::zeroOneKnapsack(50, weights, values) == 220,
        "0/1 Knapsack"
    );

    std::vector<int> coins = {1, 3, 4};

    check(
        Optimization::minimumCoins(coins, 6) == 2,
        "Minimum Coins"
    );

    std::vector<int> impossibleCoins = {4, 6};

    check(
        Optimization::minimumCoins(impossibleCoins, 5) == -1,
        "Impossible Coin Amount"
    );

    check(
        Optimization::minimumStepsToOne(10) == 3,
        "Minimum Steps to One"
    );

    check(
        Optimization::minimumStepsToOne(1) == 0,
        "Minimum Steps Base Case"
    );

    bool invalidCapacityDetected = false;

    try {
        Optimization::zeroOneKnapsack(-1, weights, values);
    } catch (const std::invalid_argument&) {
        invalidCapacityDetected = true;
    }

    check(
        invalidCapacityDetected,
        "Negative Capacity Validation"
    );

    bool invalidAmountDetected = false;

    try {
        Optimization::minimumCoins(coins, -5);
    } catch (const std::invalid_argument&) {
        invalidAmountDetected = true;
    }

    check(
        invalidAmountDetected,
        "Negative Amount Validation"
    );

    std::cout << "\nPassed: " << passed
              << "\nFailed: " << failed << "\n";

    return failed == 0 ? 0 : 1;
}
