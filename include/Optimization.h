
#ifndef OPTIMIZATION_H
#define OPTIMIZATION_H

#include <algorithm>
#include <vector>
#include <stdexcept>
#include <limits>

class Optimization {
public:
    struct Activity {
        int start;
        int finish;
    };

    struct Item {
        double weight;
        double value;
    };

    static std::vector<Activity> activitySelection(
        std::vector<Activity> activities
    ) {
        for (const auto& activity : activities) {
            if (activity.start > activity.finish) {
                throw std::invalid_argument("Invalid activity interval.");
            }
        }

        std::sort(
            activities.begin(),
            activities.end(),
            [](const Activity& a, const Activity& b) {
                return a.finish < b.finish;
            }
        );

        std::vector<Activity> selected;

        if (activities.empty()) {
            return selected;
        }

        selected.push_back(activities[0]);
        int lastFinish = activities[0].finish;

        for (std::size_t i = 1; i < activities.size(); ++i) {
            if (activities[i].start >= lastFinish) {
                selected.push_back(activities[i]);
                lastFinish = activities[i].finish;
            }
        }

        return selected;
    }

    static double fractionalKnapsack(
        double capacity,
        std::vector<Item> items
    ) {
        if (capacity < 0) {
            throw std::invalid_argument("Capacity cannot be negative.");
        }

        for (const auto& item : items) {
            if (item.weight <= 0 || item.value < 0) {
                throw std::invalid_argument("Invalid item.");
            }
        }

        std::sort(
            items.begin(),
            items.end(),
            [](const Item& a, const Item& b) {
                return a.value / a.weight > b.value / b.weight;
            }
        );

        double totalValue = 0;

        for (const auto& item : items) {
            if (capacity <= 0) {
                break;
            }

            if (item.weight <= capacity) {
                capacity -= item.weight;
                totalValue += item.value;
            } else {
                totalValue += item.value * (capacity / item.weight);
                capacity = 0;
            }
        }

        return totalValue;
    }

    static int zeroOneKnapsack(
        int capacity,
        const std::vector<int>& weights,
        const std::vector<int>& values
    ) {
        validateKnapsack(capacity, weights, values);

        int n = static_cast<int>(weights.size());

        std::vector<std::vector<int>> dp(
            n + 1,
            std::vector<int>(capacity + 1, 0)
        );

        for (int i = 1; i <= n; ++i) {
            for (int w = 0; w <= capacity; ++w) {
                dp[i][w] = dp[i - 1][w];

                if (weights[i - 1] <= w) {
                    dp[i][w] = std::max(
                        dp[i][w],
                        values[i - 1] +
                        dp[i - 1][w - weights[i - 1]]
                    );
                }
            }
        }

        return dp[n][capacity];
    }

    static int minimumCoins(
        const std::vector<int>& coins,
        int amount
    ) {
        if (amount < 0) {
            throw std::invalid_argument("Amount cannot be negative.");
        }

        for (int coin : coins) {
            if (coin <= 0) {
                throw std::invalid_argument("Coin values must be positive.");
            }
        }

        const int INF = std::numeric_limits<int>::max() / 2;

        std::vector<int> dp(amount + 1, INF);
        dp[0] = 0;

        for (int current = 1; current <= amount; ++current) {
            for (int coin : coins) {
                if (coin <= current && dp[current - coin] != INF) {
                    dp[current] = std::min(
                        dp[current],
                        dp[current - coin] + 1
                    );
                }
            }
        }

        return dp[amount] == INF ? -1 : dp[amount];
    }

    static int minimumStepsToOne(int n) {
        if (n < 1) {
            throw std::invalid_argument("Input must be positive.");
        }

        std::vector<int> dp(n + 1, 0);

        for (int i = 2; i <= n; ++i) {
            dp[i] = dp[i - 1] + 1;

            if (i % 2 == 0) {
                dp[i] = std::min(dp[i], dp[i / 2] + 1);
            }

            if (i % 3 == 0) {
                dp[i] = std::min(dp[i], dp[i / 3] + 1);
            }
        }

        return dp[n];
    }

private:
    static void validateKnapsack(
        int capacity,
        const std::vector<int>& weights,
        const std::vector<int>& values
    ) {
        if (capacity < 0) {
            throw std::invalid_argument("Capacity cannot be negative.");
        }

        if (weights.size() != values.size()) {
            throw std::invalid_argument(
                "Weights and values must have equal sizes."
            );
        }

        for (std::size_t i = 0; i < weights.size(); ++i) {
            if (weights[i] <= 0 || values[i] < 0) {
                throw std::invalid_argument("Invalid item data.");
            }
        }
    }
};

#endif
